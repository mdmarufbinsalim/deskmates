#include "animation/pose.h"
#include "raymath.h"

#include <initializer_list>

void setLimbs(Pose &pose, float frontLeft, float frontRight, float backLeft, float backRight) {
    pose.limbs[0] = frontLeft;
    pose.limbs[1] = frontRight;
    pose.limbs[2] = backLeft;
    pose.limbs[3] = backRight;
}

Pose mirror(const Pose &pose) {
    Pose result = pose;
    for (float Pose::*angle : {&Pose::bodySway, &Pose::headYaw, &Pose::headTilt, &Pose::tailYaw,
                               &Pose::spineCurl, &Pose::tailCurl})
        result.*angle = -(pose.*angle);
    setLimbs(result, pose.limbs[1], pose.limbs[0], pose.limbs[3], pose.limbs[2]);
    result.armRaise[0] = pose.armRaise[1];
    result.armRaise[1] = pose.armRaise[0];
    for (int i = 0; i < 2; i++) {
        result.armTwist[i] = pose.armTwist[1 - i];
        result.elbows[i] = pose.elbows[1 - i];
        result.knees[i] = pose.knees[1 - i];
    }
    return result;
}

Pose blend(const Pose &from, const Pose &to, float amount) {
    Pose result;
    result.height = Lerp(from.height, to.height, amount);
    result.bodyPitch = Lerp(from.bodyPitch, to.bodyPitch, amount);
    result.bodySway = Lerp(from.bodySway, to.bodySway, amount);
    result.slump = Lerp(from.slump, to.slump, amount);
    result.flatten = Lerp(from.flatten, to.flatten, amount);
    result.headYaw = Lerp(from.headYaw, to.headYaw, amount);
    result.headPitch = Lerp(from.headPitch, to.headPitch, amount);
    result.headDrop = Lerp(from.headDrop, to.headDrop, amount);
    result.headTilt = Lerp(from.headTilt, to.headTilt, amount);
    result.headLevel = Lerp(from.headLevel, to.headLevel, amount);
    result.tailYaw = Lerp(from.tailYaw, to.tailYaw, amount);
    result.tailPitch = Lerp(from.tailPitch, to.tailPitch, amount);
    result.tailDrop = Lerp(from.tailDrop, to.tailDrop, amount);
    result.spineCurl = Lerp(from.spineCurl, to.spineCurl, amount);
    result.tailCurl = Lerp(from.tailCurl, to.tailCurl, amount);
    result.wristBend = Lerp(from.wristBend, to.wristBend, amount);
    for (int i = 0; i < 4; i++) result.limbs[i] = Lerp(from.limbs[i], to.limbs[i], amount);
    for (int i = 0; i < 2; i++) {
        result.armRaise[i] = Lerp(from.armRaise[i], to.armRaise[i], amount);
        result.armTwist[i] = Lerp(from.armTwist[i], to.armTwist[i], amount);
        result.elbows[i] = Lerp(from.elbows[i], to.elbows[i], amount);
        result.knees[i] = Lerp(from.knees[i], to.knees[i], amount);
    }
    return result;
}
