#pragma once
#include <atomic>
#include "glm/glm.hpp"

extern bool multithreading;
extern unsigned int threadcount;
extern std::atomic<int> activethreads;
extern std::atomic<bool> launchie;
extern std::atomic<bool> isWpressed;
extern std::atomic<bool> isApressed;
extern std::atomic<bool> isSpressed;
extern std::atomic<bool> isDpressed;
extern std::atomic<bool> isEpressed;
extern std::atomic<bool> isQpressed;
extern std::atomic<bool> capturekeyboard;

extern std::atomic<int> GLOBAL_THREADSAFE_ID;

extern glm::vec3 campos1;
extern glm::vec3 campos2;

extern bool animationsareordered1;
extern bool animationsareordered2;
