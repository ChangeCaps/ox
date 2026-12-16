#ifndef WORLD_GLSL
#define WORLD_GLSL

struct BvhNode {
    vec3 min;
    uint idx;
    vec3 max;
    uint end;
};

struct Volume {
    mat4 matrix;
    mat4 matrixInv;
};

layout (set = 2, binding = 0) readonly buffer Bvh {
    BvhNode[] nodes;
} bvh;

layout (set = 2, binding = 1) readonly buffer Volumes {
    Volume[] volumes;
};

#endif
