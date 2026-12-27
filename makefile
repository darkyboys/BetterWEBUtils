CXX      := g++
PKGCFLAGS := $(shell pkg-config --cflags gtk+-3.0 webkit2gtk-4.1)
PKGLIBS   := $(shell pkg-config --libs gtk+-3.0 webkit2gtk-4.1)
CXXFLAGS := -std=c++17 -Wall -O2 $(PKGCFLAGS)
LDFLAGS  := $(PKGLIBS)

.PHONY: all clean install
all: web_search web_fetch web_search_images

web_search: web_search.cc webui/webui.o
	${CXX} -o web_search web_search.cc webui/webui.o ${CXXFLAGS} ${LDFLAGS}

web_search_images: web_search_images.cc webui/webui.o
	${CXX} -o web_search_images web_search_images.cc webui/webui.o ${CXXFLAGS} ${LDFLAGS}

web_fetch: web_fetch.cc webui/webui.o
	${CXX} -o web_fetch web_fetch.cc webui/webui.o ${CXXFLAGS} ${LDFLAGS}


clean:
	rm -rf web_search web_search_images web_fetch

install:
	mv web_search web_search_images web_fetch ~/.local/share/openutilsmcp/utils