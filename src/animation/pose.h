#pragma once

// Angles are in radians, distances in voxels.
struct Pose {
    float height;
    float bodyPitch;
    float bodySway;
    float headYaw, headPitch, headDrop;
    float tailYaw, tailPitch;
    float limbs[4];  // front left, front right, back left, back right
    float armRaise[2];  // sideways lift of the front limbs
};

void setLimbs(Pose &pose, float frontLeft, float frontRight, float backLeft, float backRight);
Pose blend(const Pose &from, const Pose &to, float amount);
