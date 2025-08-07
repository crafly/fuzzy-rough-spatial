CFLAGS  := 
#$(shell pkg-config --cflags gtkmm-2.4 libxml-2.0)
DFLAGS := -l pthread -l boost_filesystem -l boost_system 
#$(shell pkg-config --libs  gtkmm-2.4 libxml-2.0)
CPP := g++ -O2
CC  := gcc -O2
CPP := g++ -g
CC  := gcc -g
GDALLIB := $(shell gdal-config --libs )
GDALINC := $(shell gdal-config --cflags )
#INCDIR_TMP := $(shell ls -F)
#INCDIR := $( $(INCDIR_TMP) )
INC := -I. -I./include
SRCS := $(wildcard lib/*.cc)
DEPS := $(patsubst %.cc, %.o, $(SRCS))
PROGS := $(wildcard *.cc)
PROGDEPS := $(patsubst %.cc, %.o, $(PROGS))

all: $(PROGDEPS) $(DEPS)
	$(CPP) -o spatial_att_heterogenity spatial_att_heterogenity.o $(DEPS) $(GDALLIB) $(DFLAGS)
	$(CPP) -o singleatt singleatt.o $(DEPS) $(GDALLIB) $(DFLAGS)
	$(CPP) -o feature_interaction feature_interaction.o $(DEPS) $(GDALLIB) $(DFLAGS)
	$(CPP) -o fuzzification fuzzification.o $(DEPS) $(GDALLIB) $(DFLAGS)

.cc.o:
	$(CPP) -c -o $@ $< $(INC) $(GDALINC) $(CFLAGS)
.c.o:
	$(CC) -c -o $@ $< $(INC)
clean:
	@-find ./ -name "*.o"|xargs rm
	@#-find ./ -name "*~"|xargs rm
	@-rm spatial_att_heterogenity singleatt feature_interaction
indent:
	find ./ -name "*.cpp" -exec indent -linux {} \;
	find ./ -name "*.h" -exec indent -linux {} \;
