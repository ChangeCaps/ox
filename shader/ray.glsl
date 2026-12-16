#ifndef RAY_GLSL
#define RAY_GLSL

#define MAX_DISTANCE 1e10f

struct Ray {
    vec3 origin;
    vec3 direction;
    vec3 directionInv;
};

struct RayHit {
    vec3 position;
    vec3 normal;
};

Ray newRay(vec3 origin, vec3 direction) {
    return Ray(origin, direction, 1.0 / direction);
}

float intersectBounds(Ray ray, vec3 boundsMin, vec3 boundsMax) {
    vec3 tMin = (boundsMin - ray.origin) * ray.directionInv;
    vec3 tMax = (boundsMax - ray.origin) * ray.directionInv;

    vec3 tmin = min(tMin, tMax);
    vec3 tmax = max(tMin, tMax);

    float near = max(max(tmin.x, tmin.y), tmin.z);
    float far = min(min(tmax.x, tmax.y), tmax.z);

    if (near > far || far < 0.0) return MAX_DISTANCE;
    return max(near, 0.0);
}

float projectUnitCube(Ray ray) {
    vec3 tMin = (vec3(-0.5) - ray.origin) * ray.directionInv;
    vec3 tMax = (vec3(+0.5) - ray.origin) * ray.directionInv;

    vec3 tmin = min(tMin, tMax);
    vec3 tmax = max(tMin, tMax);

    float near = max(max(tmin.x, tmin.y), tmin.z);
    float far = min(min(tmax.x, tmax.y), tmax.z);

    if (near > far || far < 0.0) return MAX_DISTANCE;
    return max(near, 0.0);
}

Ray transformRay(mat4 mat, Ray ray) {
    ray.origin = (mat * vec4(ray.origin, 1.0)).xyz;
    ray.direction = (mat * vec4(ray.direction, 0.0)).xyz;
    ray.directionInv = 1.0 / ray.direction;

    return ray;
}

#endif
