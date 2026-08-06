#include <iostream>
#include <atomic>
#include <algorithm>
#include "glm/glm.hpp"
#include "global.h"
#include "Scene.h"
#include "ticksys.h"

std::vector<int> usedvalues;

bool animationsareordered1 = false;
bool animationsareordered2 = false;

bool waslaunched = false;

bool comp(const Keyframe& a, const Keyframe& b) {
    return a.tickid < b.tickid;
}

int sortallkeyframes() {
    for (int i = 0; i < Animations.size(); i++) {
        std::sort(Animations[i].Content.begin(), Animations[i].Content.end(), comp);
    }
    std::cout << "Successfully ordered keyframes in all animations!\n";
    return 0;
}

float calcsmoothstep(float currentstep) {
    return (3.0f * (currentstep * currentstep)) - (2.0f * (currentstep * currentstep * currentstep));
}

glm::vec3 CalcAnimationStep(glm::vec3 startvar, glm::vec3 endvar, int starttick, int endtick, int ticksincestart, bool linear) {
    if (linear == true) {
        int tickdif = endtick - starttick;
        glm::vec3 difference = endvar - startvar;
        glm::vec3 steptick = difference / glm::vec3(tickdif);
        int tickfromlastkeyframe = ticksincestart - starttick;
        glm::vec3 displacement = steptick * glm::vec3(tickfromlastkeyframe);
        return displacement + startvar;
    } else {
        int ticksincelastkeyframe = ticksincestart - starttick;
        int tickdif = endtick - starttick;
        float percentofway = float(ticksincelastkeyframe) / float(tickdif);
        float smoothstep = calcsmoothstep(percentofway);
        glm::vec3 difference = endvar - startvar;
        glm::vec3 steptick = difference * smoothstep;
        return steptick + startvar;
    }
}

void HandleAnimation(bool islaunched) {

    if (islaunched == true) {
        if (waslaunched == false) {
            starttick = currentick.load(std::memory_order_relaxed) + (currentcycle * 60);
        }
        for (int i = 0; i < Objects.size(); i++) {
            Object& activeobj = Objects[i];
            Animation& activeanim = Animations[activeobj.animationid];

            if (activeobj.animated && activeanim.ontrigger == false && activeanim.Content.size() != 0) {
                unsigned int ticksincestart = (currentick.load(std::memory_order_relaxed) + (currentcycle * 60) - starttick);
                if (activeanim.length >= ticksincestart && activeanim.repeating == false) {
                    int nextkeyframeid = -1;
                    for (int j = 0; j < activeanim.Content.size(); j++) {
                        nextkeyframeid = j;
                        int currentickid = activeanim.Content[j].tickid;
                        if (currentickid >= ticksincestart) {
                            break;
                        }
                    }
                    if (nextkeyframeid != -1) {
                        if (activeanim.Content[nextkeyframeid].tickid != activeanim.Content[0].tickid) {
                            Keyframe& lastkeyframe = activeanim.Content[nextkeyframeid - 1];
                            Keyframe& nextkeyframe = activeanim.Content[nextkeyframeid];
                            if (GLOBAL_THREADSAFE_ID.load(std::memory_order_relaxed) == 0) {
                                Objects[i].animpos2 = CalcAnimationStep(lastkeyframe.pos, nextkeyframe.pos, lastkeyframe.tickid, nextkeyframe.tickid, ticksincestart, nextkeyframe.linear);
                                Objects[i].animrot2 = CalcAnimationStep(lastkeyframe.rotation, nextkeyframe.rotation, lastkeyframe.tickid, nextkeyframe.tickid, ticksincestart, nextkeyframe.linear);
                                Objects[i].animsca2 = CalcAnimationStep(lastkeyframe.scale, nextkeyframe.scale, lastkeyframe.tickid, nextkeyframe.tickid, ticksincestart, nextkeyframe.linear);
                            } else {
                                Objects[i].animpos1 = CalcAnimationStep(lastkeyframe.pos, nextkeyframe.pos, lastkeyframe.tickid, nextkeyframe.tickid, ticksincestart, nextkeyframe.linear);
                                Objects[i].animrot1 = CalcAnimationStep(lastkeyframe.rotation, nextkeyframe.rotation, lastkeyframe.tickid, nextkeyframe.tickid, ticksincestart, nextkeyframe.linear);
                                Objects[i].animsca1 = CalcAnimationStep(lastkeyframe.scale, nextkeyframe.scale, lastkeyframe.tickid, nextkeyframe.tickid, ticksincestart, nextkeyframe.linear);
                            }
                        } else {
                            if (GLOBAL_THREADSAFE_ID.load(std::memory_order_relaxed) == 0) {
                                Objects[i].animpos2 = activeanim.Content[0].pos;
                                Objects[i].animrot2 = activeanim.Content[0].rotation;
                                Objects[i].animsca2 = activeanim.Content[0].scale;
                            } else {
                                Objects[i].animpos1 = activeanim.Content[0].pos;
                                Objects[i].animrot1 = activeanim.Content[0].rotation;
                                Objects[i].animsca1 = activeanim.Content[0].scale;
                            }
                        }
                    }
                } else if (activeanim.repeating == true) {
                    int nextkeyframeid = -1;
                    int currentickid = glm::floor(float(ticksincestart) / float(activeanim.length));
                    int ticksincelastcycle = 0;
                    if (ticksincestart <= activeanim.length) {
                        ticksincelastcycle = ticksincestart;
                    } else {
                        ticksincelastcycle = ticksincestart - (currentickid * activeanim.length);
                    }
                    for (int j = 0; j < activeanim.Content.size(); j++) {
                        nextkeyframeid = j;
                        int keyframetickid = activeanim.Content[j].tickid;
                        if (keyframetickid >= ticksincelastcycle) {
                            break;
                        }
                    }
                    if (nextkeyframeid != -1) {
                        Keyframe lastkeyframe;
                        Keyframe nextkeyframe;
                        if (nextkeyframeid > 0) {
                            nextkeyframe = activeanim.Content[nextkeyframeid];
                            lastkeyframe = activeanim.Content[nextkeyframeid - 1];
                        } else {
                            nextkeyframe = activeanim.Content[0];
                            lastkeyframe = activeanim.Content.back();
                        }
                        if (nextkeyframe.tickid != lastkeyframe.tickid) {
                            if (GLOBAL_THREADSAFE_ID.load(std::memory_order_relaxed) == 0) {
                                Objects[i].animpos2 = CalcAnimationStep(lastkeyframe.pos, nextkeyframe.pos, lastkeyframe.tickid, nextkeyframe.tickid, ticksincelastcycle, nextkeyframe.linear);
                                Objects[i].animrot2 = CalcAnimationStep(lastkeyframe.rotation, nextkeyframe.rotation, lastkeyframe.tickid, nextkeyframe.tickid, ticksincelastcycle, nextkeyframe.linear);
                                Objects[i].animsca2 = CalcAnimationStep(lastkeyframe.scale, nextkeyframe.scale, lastkeyframe.tickid, nextkeyframe.tickid, ticksincelastcycle, nextkeyframe.linear);
                            } else {
                                Objects[i].animpos1 = CalcAnimationStep(lastkeyframe.pos, nextkeyframe.pos, lastkeyframe.tickid, nextkeyframe.tickid, ticksincelastcycle, nextkeyframe.linear);
                                Objects[i].animrot1 = CalcAnimationStep(lastkeyframe.rotation, nextkeyframe.rotation, lastkeyframe.tickid, nextkeyframe.tickid, ticksincelastcycle, nextkeyframe.linear);
                                Objects[i].animsca1 = CalcAnimationStep(lastkeyframe.scale, nextkeyframe.scale, lastkeyframe.tickid, nextkeyframe.tickid, ticksincelastcycle, nextkeyframe.linear);
                            }
                        }
                    }

                } else { // if animation already ended
                    if (GLOBAL_THREADSAFE_ID.load(std::memory_order_relaxed) == 0) {
                        Objects[i].animpos2 = activeanim.Content.back().pos;
                        Objects[i].animrot2 = activeanim.Content.back().rotation;
                        Objects[i].animsca2 = activeanim.Content.back().scale;
                    } else {
                        Objects[i].animpos1 = activeanim.Content.back().pos;
                        Objects[i].animrot1 = activeanim.Content.back().rotation;
                        Objects[i].animsca1 = activeanim.Content.back().scale;
                    }
                }
            }

        }
    }

    waslaunched = islaunched;
}

void ANIM_LOOP() {
    for (int i = 0; i < Objects.size(); i++) {
        if (Objects[i].animated && launchie.load(std::memory_order_relaxed) == true) {
            if (GLOBAL_THREADSAFE_ID.load(std::memory_order_relaxed) == 0) {
                Objects[i].position = Objects[i].animpos1;
                Objects[i].rotation = Objects[i].animrot1;
                Objects[i].scale = Objects[i].animsca1;
            } else {
                Objects[i].position = Objects[i].animpos2;
                Objects[i].rotation = Objects[i].animrot2;
                Objects[i].scale = Objects[i].animsca2;
            }
        }
    }
}


