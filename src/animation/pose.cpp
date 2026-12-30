#include "animation/pose.h"
#include "raymath.h"

void setLimbs(Pose &pose, float frontLeft, float frontRight, float backLeft, float backRight) {
    pose.limbs[0] = frontLeft;
    pose.limbs[1] = frontRight;
    pose.limbs[2] = backLeft;
    pose.limbs[3] = backRight;
}

Pose blend(const Pose &from, const Pose &to, float amount) {
    Pose result;
    result.height = Lerp(from.height, to.height, amount);
    result.bodyPitch = Lerp(from.bodyPitch, to.bodyPitch, amount);
    result.bodySway = Lerp(from.bodySway, to.bodySway, amount);
    result.headYaw = Lerp(from.headYaw, to.headYaw, amount);
    result.headPitch = Lerp(from.headPitch, to.headPitch, amount);
    result.headDrop = Lerp(from.headDrop, to.headDrop, amount);
    result.tailYaw = Lerp(from.tailYaw, to.tailYaw, amount);
    result.tailPitch = Lerp(from.tailPitch, to.tailPitch, amount);
    for (int i = 0; i < 4; i++) result.limbs[i] = Lerp(from.limbs[i], to.limbs[i], amount);
    for (int i = 0; i < 2; i++)
        result.armRaise[i] = Lerp(from.armRaise[i], to.armRaise[i], amount);
    return result;
}
