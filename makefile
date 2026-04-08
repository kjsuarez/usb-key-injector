#
#             LUFA Library
#     Copyright (C) Dean Camera, 2021.
#
#  dean [at] fourwalledcubicle [dot] com
#           www.lufa-lib.org
#
# --------------------------------------
#         LUFA Project Makefile.
# --------------------------------------

# Run "make help" for target help.

MCU          = atmega32u4
ARCH         = AVR8
BOARD        = BOARD_MICRO
F_CPU        = 16000000
F_USB        = $(F_CPU)
OPTIMIZATION = s
TARGET       = Keyboard
SRC          = $(TARGET).c Descriptors.c Dictionary.c $(LUFA_SRC_USB) $(LUFA_SRC_USBCLASS)
LUFA_PATH    = ./LUFA
CC_FLAGS     = -DUSE_LUFA_CONFIG_HEADER -IConfig/
LD_FLAGS     =
TEST_PATH    = ./tests
TEST_BUILD   = $(TEST_PATH)/build


INPUT = "this is a test of how many key presses are lost when we don't wait to start typing"
CC_FLAGS += -DINPUT=\"$(INPUT)\"
CC_FLAGS += -I./unity/src

AVRDUDE_PROGRAMMER = avr109
AVRDUDE_PORT = /dev/ttyACM0

# Default target
all:

# Tests
.PHONY: test
test: $(TEST_PATH)/TestDictionary
	$(TEST_BUILD)/TestDictionary
$(TEST_PATH)/TestDictionary: $(TEST_PATH)/TestDictionary.c
	gcc -DTEST=TRUE $(TEST_PATH)/TestDictionary.c Dictionary.c -I. -I$(TEST_PATH) -I./unity/src unity/src/unity.c -o $(TEST_BUILD)/TestDictionary



# Include LUFA-specific DMBS extension modules
DMBS_LUFA_PATH ?= $(LUFA_PATH)/Build/LUFA
include $(DMBS_LUFA_PATH)/lufa-sources.mk
include $(DMBS_LUFA_PATH)/lufa-gcc.mk

# Include common DMBS build system modules
DMBS_PATH      ?= $(LUFA_PATH)/Build/DMBS/DMBS
include $(DMBS_PATH)/core.mk
include $(DMBS_PATH)/cppcheck.mk
include $(DMBS_PATH)/doxygen.mk
include $(DMBS_PATH)/dfu.mk
include $(DMBS_PATH)/gcc.mk
include $(DMBS_PATH)/hid.mk
include $(DMBS_PATH)/avrdude.mk
include $(DMBS_PATH)/atprogram.mk
