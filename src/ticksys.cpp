#include "ticksys.h"
#include "Camera.h"
#include "global.h"
#include "GUI.h"
#include <thread>
#include <chrono>
#include <atomic>
#include <iostream>
#include <mutex>
#include <barrier>
#include "glfw3.h"
#include "animan.h"
#include "Scene.h"

bool leaveloop = false;
bool islaunched = false;

bool switchglobalsafety = false;

std::atomic<bool> fatalerror = false;
std::atomic<bool> launchie = false;
std::atomic<int> currentick = 0;
std::atomic<int> activethreads = 1;
std::atomic<int> GLOBAL_THREADSAFE_ID = 0;

const double tickrate = 1.0 / 60.0;

unsigned int starttick = 0;
unsigned int currentcycle = 0;

void ticktime(Camera& cam, GLFWwindow* window) { //small for now but eventually all physics commands will run on this thread
    activethreads.fetch_add(1, std::memory_order_relaxed);
    while (!fatalerror.load(std::memory_order_relaxed)) {
        auto tickstart = std::chrono::steady_clock::now();
        unsigned int currenthreadcount = activethreads.load(std::memory_order_relaxed);
        int oldtick = currentick.fetch_add(1, std::memory_order_relaxed); //add 1 and return the OLD value.
        if (currentick >= 60) {
            currentick.store(0, std::memory_order_relaxed);
            currentcycle += 1;
        }
        /*
        TICK WISE CODE GOES DOWN BELOW
        */

        islaunched = launchie.load(std::memory_order_relaxed);

        //Animation implementation
        HandleAnimation(islaunched);

        cam.HandleInput(window);

        /*
        TICK CODE ENDS HERE
        */

        if (GLOBAL_THREADSAFE_ID.load(std::memory_order_relaxed) == 0) {
            GLOBAL_THREADSAFE_ID.store(1, std::memory_order_relaxed);
        } else {
            GLOBAL_THREADSAFE_ID.store(0, std::memory_order_relaxed);
        }

        using double_seconds = std::chrono::duration<double>; //make it so you can add a double as a time duration
        auto tickend = std::chrono::steady_clock::now();
        while (tickend - tickstart < double_seconds(tickrate)) {
            tickend = std::chrono::steady_clock::now(); //much more consistent and accurate than std::chrono waiting commands.
        }
    }
    return;
}
