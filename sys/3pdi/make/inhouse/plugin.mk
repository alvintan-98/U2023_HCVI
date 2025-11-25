#------------------------------------------------------------------------------
#
# Common makefile for inhouse 3rd-party plugin developers.
#
#------------------------------------------------------------------------------

export PROJECT_LOGO := /vobs/sys/api_doc/img/CohuLogo44px.jpg
export HTML_HEADER := /vobs/sys/api_doc/html/UnisonAPIHeader.html
export HTML_FOOTER := /vobs/sys/3pdi/doc/html/pluginFooter.html
export HTML_EXTRA_STYLESHEET := /vobs/sys/api_doc/html/customStylesheet.css
IMAGE_PATH += /vobs/sys/api_doc/img

# Provide a footer page that has no hot link to the Unison help,
# add the footer as a dependency for the dox make.
ifdef PROJECT_NAME
$(PLUGIN_DEST)/include/$(TARGET).gpdb:: $(HTML_FOOTER)
endif

