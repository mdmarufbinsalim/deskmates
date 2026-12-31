#pragma once

// Angles are in radians, distances in voxels.
struct Pose {
    float height;
    float bodyPitch;
    float bodySway;
    float slump;  // slope of the back down to the head, which stays level
    float flatten;  // how much of its height the body loses when it relaxes
    float headYaw, headPitch, headDrop;
    float headTilt;  // towards a shoulder
    float headLevel;  // how much of the body's pitch the head makes up for
    float tailYaw, tailPitch, tailDrop;
    float limbs[4];  // front left, front right, back left, back right
    float armRaise[2];  // sideways lift of the front limbs
    float armTwist[2];  // around their length, outwards
    // Bends within a part, as the angle between its two ends.
    float spineCurl, tailCurl;
    float wristBend;  // of all paws, forwards
    // In the middle of the limbs, if they have a joint there. Forwards.
    float elbows[2], knees[2];
};

void setLimbs(Pose &pose, float frontLeft, float frontRight, float backLeft, float backRight);
// The same pose with left and right swapped.
Pose mirror(const Pose &pose);
Pose blend(const Pose &from, const Pose &to, float amount);
