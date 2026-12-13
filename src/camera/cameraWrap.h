// cameraWrap.h
#pragma once
#include <OV7670.h>

class CameraWrap {
private:
    OV7670 *camera;
    unsigned long lastFrameTime;
    unsigned long frameIntervalMs; 

public:
    CameraWrap();
    unsigned char* getFrameBuffer();
    int getFrameSize();
};