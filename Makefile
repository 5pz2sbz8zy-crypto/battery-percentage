main_ARM_SOURCES := main.c
include $(or $(SDK),$(error set SDK to an unpacked RVX SDK))/rv.mk
