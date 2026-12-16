#ifndef TRACE_GLSL
#define TRACE_GLSL

#include "world.glsl"
#include "ray.glsl"

struct TraceStats {
    uint boundsTests;
    uint volumeTests;
};

bool traceVolume(Ray ray, out RayHit hit, Volume volume) {
    Ray localRay = transformRay(volume.matrixInv, ray);
    float t = projectUnitCube(localRay);
    if (t == MAX_DISTANCE) return false;

    localRay.origin += t * localRay.direction;
    hit.position = localRay.origin;

    return true;
}

bool traceWorld(Ray ray, out RayHit hit, inout TraceStats stats) {
    float minDistance = MAX_DISTANCE;

    // initialize stack, starting at the root node
    uint[32] stack;
    uint stackIndex = 0;
    stack[stackIndex++] = 0;

    RayHit volumeHit;

    while (stackIndex-- > 0) {
        uint nodeIndex = stack[stackIndex];
        BvhNode node = bvh.nodes[nodeIndex];

        if (node.end == 0) {
            uint aIndex = node.idx + 0;
            uint bIndex = node.idx + 1;

            BvhNode aChild = bvh.nodes[aIndex];
            BvhNode bChild = bvh.nodes[bIndex];

            float aDistance = intersectBounds(ray, aChild.min, aChild.max);
            float bDistance = intersectBounds(ray, bChild.min, bChild.max);
            stats.boundsTests += 2;

            if (aDistance > bDistance) {
                if (aDistance < minDistance) stack[stackIndex++] = aIndex;
                if (bDistance < minDistance) stack[stackIndex++] = bIndex;
            } else {
                if (bDistance < minDistance) stack[stackIndex++] = bIndex;
                if (aDistance < minDistance) stack[stackIndex++] = aIndex;
            }

            continue;
        }

        for (uint i = node.idx; i < node.end; i++) {
            stats.volumeTests += 1;

            if (!traceVolume(ray, volumeHit, volumes[i])) continue;

            float volumeDistance = distance(ray.origin, volumeHit.position);

            if (volumeDistance < minDistance) {
                minDistance = volumeDistance;
                hit = volumeHit;
            }
        }
    }

    return minDistance < MAX_DISTANCE;
}

#endif
