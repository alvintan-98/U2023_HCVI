#!/vobs/source/third_party/python/venv/bin/python

import alltypes
import unittest
import asyncio

from servant import MyAll

def getMembers(s):
    return [i for i in dir(s) if not i.startswith('__')]

def async_test(coro):
    def wrapper(*args, **kwargs):
        loop = asyncio.new_event_loop()
        return loop.run_until_complete(coro(*args, **kwargs))
    return wrapper

class TestPybind(unittest.TestCase):
    def test_docstr(self):
        self.assertEqual(alltypes.__doc__, "Python test alltypes")

    def test_enum(self):
        self.assertNotEqual(alltypes.Color.Red, alltypes.Color.Green)

    def test_struct(self):
        s = alltypes.OuterStruct()
        self.assertEqual(getMembers(s), ["nested"])
        self.assertEqual(getMembers(s.nested), ["ints"])
        self.assertTrue(isinstance(s.nested.ints, list))
        # Note that we aren't using pybind11 stl_bind so
        # append and similar APIs don't work directly on the member
        # Instead, we have to directly assign:
        s.nested.ints = [1,2]
        self.assertEqual(s.nested.ints, [1, 2])

    def test_union(self):
        s = alltypes.OuterUnion()
        self.assertEqual(getMembers(s), ["medium", "nested"])
        s.medium = 4.2
        self.assertEqual(s.medium, 4.2)
        with self.assertRaises(RuntimeError):
            s.nested
        s.nested = alltypes.InnerUnion()
        with self.assertRaises(RuntimeError):
            s.medium
        s.nested.smaller = 5
        with self.assertRaises(RuntimeError):
            s.nested.bigger
        s.nested.bigger = [1,2,3]
        with self.assertRaises(RuntimeError):
            s.nested.smaller

    def runObjectTest(self, all):
        self.assertEqual(all.echoBool(True), True)
        self.assertEqual(all.echoBool(False), False)
        self.assertEqual(all.echoChar(ord('a')), ord('a'))
        self.assertEqual(all.echoChar(ord('Z')), ord('Z'))
        self.assertEqual(all.echoByte(ord('a')), ord('a'))
        self.assertEqual(all.echoByte(ord('Z')), ord('Z'))
        self.assertEqual(all.echoShort(-1000), -1000)
        self.assertEqual(all.echoUshort(1000), 1000)
        self.assertEqual(all.echoInt(-1000000), -1000000)
        self.assertEqual(all.echoUint(1000000), 1000000)
        self.assertEqual(all.echoLong(-10000000000), -10000000000)
        self.assertEqual(all.echoUlong(10000000000), 10000000000)
        self.assertEqual(all.echoFloat(10.0), 10.0)
        self.assertEqual(all.echoDouble(10.0), 10.0)
        self.assertEqual(all.echoString("goodbye world"), "goodbye world")
        self.assertEqual(all.echoColor(alltypes.Color.Green), alltypes.Color.Green)
        self.assertEqual(all.echoMap({1000000: "goodbye world"}), {1000000: "goodbye world"})

        self.assertEqual(all.echoBoolArray([True, True, False]), [True, True, False])
        self.assertEqual(all.echoCharArray([1,2,3,4,5]), [1,2,3,4,5])
        self.assertEqual(all.echoByteArray([1,2,3,4,5]), [1,2,3,4,5])
        self.assertEqual(all.echoShortArray([1,2,3,4,5]), [1,2,3,4,5])
        self.assertEqual(all.echoUshortArray([1,2,3,4,5]), [1,2,3,4,5])
        self.assertEqual(all.echoIntArray([1,2,3,4,5]), [1,2,3,4,5])
        self.assertEqual(all.echoUintArray([1,2,3,4,5]), [1,2,3,4,5])
        self.assertEqual(all.echoLongArray([1,2,3,4,5]), [1,2,3,4,5])
        self.assertEqual(all.echoUlongArray([1,2,3,4,5]), [1,2,3,4,5])
        self.assertEqual(all.echoFloatArray([1,2,3,4,5]), [1,2,3,4,5])
        self.assertEqual(all.echoDoubleArray([1,2,3,4,5]), [1,2,3,4,5])
        self.assertEqual(all.echoStringArray(["hello", "world"]), ["hello", "world"])
        self.assertEqual(all.echoColorArray([alltypes.Color.Red, alltypes.Color.Green]), [alltypes.Color.Red, alltypes.Color.Green])

        isct = alltypes.InnerStruct()
        isct.ints = [1,2,3]
        rv = all.echoMapArray([{"1": isct, "2": isct}, {"3": isct, "4": isct}])
        self.assertEqual(rv[0]["1"].ints, [1,2,3])
        self.assertEqual(rv[0]["2"].ints, [1,2,3])
        self.assertEqual(rv[1]["3"].ints, [1,2,3])
        self.assertEqual(rv[1]["4"].ints, [1,2,3])

        self.assertEqual(all.echoIntArrayArray([[1,2,3], [4,5,6]]), [[1,2,3], [4,5,6]])
        self.assertEqual(all.echoColorArrayArray(
            [[alltypes.Color.Red, alltypes.Color.Green], [alltypes.Color.Green, alltypes.Color.Green]]),
            [[alltypes.Color.Red, alltypes.Color.Green], [alltypes.Color.Green, alltypes.Color.Green]])

        os1 = alltypes.OuterStruct()
        os1.nested.ints = [1,2,3]
        os2 = alltypes.OuterStruct()
        os2.nested.ints = [4,5,6]
        rv = all.echoStructArray([os1, os2])
        self.assertEqual(rv[0].nested.ints, [1,2,3])
        self.assertEqual(rv[1].nested.ints, [4,5,6])

        ou1 = alltypes.OuterUnion()
        ou1.medium = 1.1
        ou2 = alltypes.OuterUnion()
        ou2.nested = alltypes.InnerUnion()
        ou2.nested.bigger = [1,2,3]
        ou3 = alltypes.OuterUnion()
        ou3.nested = alltypes.InnerUnion()
        ou3.nested.smaller = 42
        rv = all.echoUnionArray([ou1, ou2, ou3])
        self.assertEqual(rv[0].medium, 1.1)
        self.assertEqual(rv[1].nested.bigger, [1,2,3])
        self.assertEqual(rv[2].nested.smaller, 42)

    async def runObjectTestAsync(self, all):
        self.assertEqual(await all.echoBool(True), True)
        self.assertEqual(await all.echoBool(False), False)
        self.assertEqual(await all.echoChar(ord('a')), ord('a'))
        self.assertEqual(await all.echoChar(ord('Z')), ord('Z'))
        self.assertEqual(await all.echoByte(ord('a')), ord('a'))
        self.assertEqual(await all.echoByte(ord('Z')), ord('Z'))
        self.assertEqual(await all.echoShort(-1000), -1000)
        self.assertEqual(await all.echoUshort(1000), 1000)
        self.assertEqual(await all.echoInt(-1000000), -1000000)
        self.assertEqual(await all.echoUint(1000000), 1000000)
        self.assertEqual(await all.echoLong(-10000000000), -10000000000)
        self.assertEqual(await all.echoUlong(10000000000), 10000000000)
        self.assertEqual(await all.echoFloat(10.0), 10.0)
        self.assertEqual(await all.echoDouble(10.0), 10.0)
        self.assertEqual(await all.echoString("goodbye world"), "goodbye world")
        self.assertEqual(await all.echoColor(alltypes.Color.Green), alltypes.Color.Green)
        self.assertEqual(await all.echoMap({1000000: "goodbye world"}), {1000000: "goodbye world"})

        self.assertEqual(await all.echoBoolArray([True, True, False]), [True, True, False])
        self.assertEqual(await all.echoCharArray([1,2,3,4,5]), [1,2,3,4,5])
        self.assertEqual(await all.echoByteArray([1,2,3,4,5]), [1,2,3,4,5])
        self.assertEqual(await all.echoShortArray([1,2,3,4,5]), [1,2,3,4,5])
        self.assertEqual(await all.echoUshortArray([1,2,3,4,5]), [1,2,3,4,5])
        self.assertEqual(await all.echoIntArray([1,2,3,4,5]), [1,2,3,4,5])
        self.assertEqual(await all.echoUintArray([1,2,3,4,5]), [1,2,3,4,5])
        self.assertEqual(await all.echoLongArray([1,2,3,4,5]), [1,2,3,4,5])
        self.assertEqual(await all.echoUlongArray([1,2,3,4,5]), [1,2,3,4,5])
        self.assertEqual(await all.echoFloatArray([1,2,3,4,5]), [1,2,3,4,5])
        self.assertEqual(await all.echoDoubleArray([1,2,3,4,5]), [1,2,3,4,5])
        self.assertEqual(await all.echoStringArray(["hello", "world"]), ["hello", "world"])
        self.assertEqual(await all.echoColorArray([alltypes.Color.Red, alltypes.Color.Green]), [alltypes.Color.Red, alltypes.Color.Green])

        isct = alltypes.InnerStruct()
        isct.ints = [1,2,3]
        rv = await all.echoMapArray([{"1": isct, "2": isct}, {"3": isct, "4": isct}])
        self.assertEqual(rv[0]["1"].ints, [1,2,3])
        self.assertEqual(rv[0]["2"].ints, [1,2,3])
        self.assertEqual(rv[1]["3"].ints, [1,2,3])
        self.assertEqual(rv[1]["4"].ints, [1,2,3])

        self.assertEqual(await all.echoIntArrayArray([[1,2,3], [4,5,6]]), [[1,2,3], [4,5,6]])
        self.assertEqual(await all.echoColorArrayArray(
            [[alltypes.Color.Red, alltypes.Color.Green], [alltypes.Color.Green, alltypes.Color.Green]]),
            [[alltypes.Color.Red, alltypes.Color.Green], [alltypes.Color.Green, alltypes.Color.Green]])

        os1 = alltypes.OuterStruct()
        os1.nested.ints = [1,2,3]
        os2 = alltypes.OuterStruct()
        os2.nested.ints = [4,5,6]
        rv = await all.echoStructArray([os1, os2])
        self.assertEqual(rv[0].nested.ints, [1,2,3])
        self.assertEqual(rv[1].nested.ints, [4,5,6])

        ou1 = alltypes.OuterUnion()
        ou1.medium = 1.1
        ou2 = alltypes.OuterUnion()
        ou2.nested = alltypes.InnerUnion()
        ou2.nested.bigger = [1,2,3]
        ou3 = alltypes.OuterUnion()
        ou3.nested = alltypes.InnerUnion()
        ou3.nested.smaller = 42
        rv = await all.echoUnionArray([ou1, ou2, ou3])
        self.assertEqual(rv[0].medium, 1.1)
        self.assertEqual(rv[1].nested.bigger, [1,2,3])
        self.assertEqual(rv[2].nested.smaller, 42)

    def test_localobject(self):
        all = alltypes.localAll(MyAll())
        self.runObjectTest(all)
        @async_test
        async def asyncTest():
            t1 = self.runObjectTestAsync(all)
            t2 = self.runObjectTestAsync(all)
            await t1
            await t2

        asyncTest()

    def test_remoteobject(self):
        all = alltypes.getAll()
        self.runObjectTest(all)
        @async_test
        async def asyncTest():
            t1 = self.runObjectTestAsync(all)
            t2 = self.runObjectTestAsync(all)
            await t1
            await t2

        asyncTest()

if __name__ == '__main__':
    unittest.main()