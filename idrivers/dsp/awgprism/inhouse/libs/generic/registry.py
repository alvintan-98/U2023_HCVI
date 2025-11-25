#!/usr/bin/python3
import pprint
#-------------------------------------------------------------------------------
class Registry(dict):
    """Registry (recursive dictionary)"""
    def __missing__(self, key):
        value = self[key] = type(self)()
        return value
    def dump(self):
        pprint.pprint(self)
    
    def find(self, key):
        if key in self: return self[key]
        for k, v in list(self.items()):
            if isinstance(v, dict):
                item = v.find(key)
                if item is not None:
                    return item

registry = Registry() 