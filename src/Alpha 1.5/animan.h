#pragma once
#include "glm/glm.hpp"

int sortallkeyframes();
glm::vec3 CalcAnimationStep(glm::vec3 startvar, glm::vec3 endvar, int starttick, int endtick, int ticksincestart, bool linear);
void HandleAnimation(bool islaunched);
void ANIM_LOOP();
