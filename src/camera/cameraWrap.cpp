#include "cameraWrap.h"

const int SIOD = 23; 
const int SIOC = 25; 
const int VSYNC = 34;
const int HREF = 22;
const int XCLK = 19;
const int PCLK = 35;
const int D0 = 4;                                                                                                                                                                    
const int D1 = 13;
const int D2 = 16; 
const int D3 = 12; 
const int D4 = 17; 
const int D5 = 27;
const int D6 = 5; 
const int D7 = 26;

CameraWrap::CameraWrap() {
    camera = new OV7670(OV7670::Mode::QQVGA_RGB565, SIOD, SIOC, VSYNC, HREF, XCLK, PCLK, D0, D1, D2, D3, D4, D5, D6, D7);
    lastFrameTime = 0;
    frameIntervalMs = 1000 / 24;
}

unsigned char* CameraWrap::getFrameBuffer() {
    if (millis() - lastFrameTime >= frameIntervalMs) {
        camera->oneFrame();
        lastFrameTime = millis();
        return camera->frame;
    }
    
    return nullptr;
}

int CameraWrap::getFrameSize() {
    return camera->xres * camera->yres * 2; 
}