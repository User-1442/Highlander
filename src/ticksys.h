#pragma once
#include "Camera.h"
#include "glfw3.h"
#include <atomic>
#include <mutex>

extern std::atomic<bool> fatalerror;
extern std::atomic<int> currentick;
extern std::mutex testmutex;
extern unsigned int currentcycle;
extern unsigned int starttick;
void ticktime(Camera& cam, GLFWwindow* window);
