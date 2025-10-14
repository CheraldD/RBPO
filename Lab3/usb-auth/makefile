CXX        = g++
CFLAGS     = -fPIC -c -Wall -std=c++14
LDFLAGS    = -shared
LIBRARIES  = -lpam -ludev -lcryptopp -lstdc++fs

SRCDIR     ?= src
SOURCES    := $(wildcard $(SRCDIR)/*.cpp)
OBJECTS    := $(SOURCES:.cpp=.o)
EXECUTABLE = pam_usb.so

PVS_CFG    ?= ./PVS-Studio.cfg
PVS_LOG=./project.tasks
POBJECTS   := $(SOURCES:.cpp=.o.PVS-Studio.log)

.PHONY: all clean install

all: $(EXECUTABLE)

# Правило для линковки и последующего конвертирования логов
$(EXECUTABLE): $(OBJECTS)
	$(CXX) -o $@ $(OBJECTS) $(LDFLAGS) $(LIBRARIES)
	plog-converter -a GA:1,2 -t errorfile $(POBJECTS) -o $(PVS_LOG)
	@echo "--> Analysis report is ready: $(PVS_LOG)"

# Правило для компиляции и анализа каждого .cpp файла
.cpp.o:
	$(CXX) $(CFLAGS) $< -o $@
	$(CXX) $(CFLAGS) $< -E -o $@.PVS-Studio.i
	pvs-studio --cfg $(PVS_CFG) --source-file $< --i-file $@.PVS-Studio.i --output-file $@.PVS-Studio.log --lic-file /home/andrew/.config/PVS-Studio/PVS-Studio.lic

clean:
	rm -f $(EXECUTABLE) $(OBJECTS) $(PVS_LOG) $(OBJECTS:=.PVS-Studio.*)

install: $(EXECUTABLE)
	cp $(EXECUTABLE) /lib/x86_64-linux-gnu/security
