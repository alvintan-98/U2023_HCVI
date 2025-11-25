include /vobs/lc-comp/cosmos/environment/make/base.mk

PIP_CACHE := /user/tools/linux/Development/python/pipcache

venv/done: requirements.txt
	-$(RM) -fr venv
	$(PYTHON3_DIR)/bin/python3 -m venv venv
	venv/bin/pip install --disable-pip-version-check --no-index --no-cache --find-links=$(PIP_CACHE) -U pip wheel
	venv/bin/pip install --disable-pip-version-check --no-index --no-cache --find-links=$(PIP_CACHE) -r requirements.txt
	$(TOUCH) $@

prebuild:: venv/done

.NO_WINK_IN: venv/done
.NO_CONFIG_REC: venv/done
