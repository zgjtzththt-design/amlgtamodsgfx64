LOCAL_PATH := $(call my-dir)

include $(CLEAR_VARS)
LOCAL_MODULE    := GraphicsMod
LOCAL_SRC_FILES := GraphicsMod.cpp
# AML headers go in jni/include/mod/ (amlmod.h, logger.h, config.h)
LOCAL_C_INCLUDES += $(LOCAL_PATH)/include
LOCAL_CPPFLAGS  += -std=c++17 -O2 -fvisibility=hidden -DNDEBUG
LOCAL_LDLIBS    += -llog
include $(BUILD_SHARED_LIBRARY)
