#include "Precomp.h"

Scene::Scene(Primitive* primitives[], Light* lights, Camera* camera, bool skydome)  : light(lights), camera(camera), skyDome(skydome) {
    for (int i = 0; i < 100; i++) {
        if (primitives[i] == nullptr) break;
        this->primitives[i] = primitives[i];
    }
    pixels = new Uint32[SCRHEIGHT * SCRWIDTH];
}

//go through the entire screen and for every pixel shoot a ray and set the pixel array
void Scene::RenderFrame() {
    for (int y = 0; y < SCRHEIGHT; y++) {
        for (int x = 0; x < SCRWIDTH; x++) {
            Ray ray = camera->GetRay(x, y);
            Color color = ShootRay(ray, 1);

            Clamp(color.x, 0, 1);
            Clamp(color.y, 0, 1);
            Clamp(color.z, 0, 1);

            color *= 255;
            pixels[x + y * SCRWIDTH] = (int)color.x + ((int)color.y << 8) + ((int)color.z << 16);
        }
    }
}
//go through a part of the screen and shoot a ray for every pixel and set the pixel array
void Scene::RenderPartOfFrame(int startX, int startY, int width, int height, int primitiveIndex) {
    for (int y = startY; y < startY + height; y++) {
        if (y > SCRHEIGHT) break;
        for (int x = startX; x < startX + width; x++) {
            if (x > SCRWIDTH) break;
            Ray ray = camera->GetRay(x, y);
            Color color = ShootRay(ray, 1, primitiveIndex);

            Clamp(color.x, 0, 1);
            Clamp(color.y, 0, 1);
            Clamp(color.z, 0, 1);

            color *= 255;
            pixels[x + y * SCRWIDTH] = (int)color.x + ((int)color.y << 8) + ((int)color.z << 16);
        }
    }
}

void Scene::RenderFrameUsingGrid() {
    int gridSize = 32;
    for (int y = 0; y < SCRHEIGHT / gridSize; y++) {
        for (int x = 0; x < SCRWIDTH / gridSize; x++) {

            int topLeftObj = CheckIfColliding(x * gridSize, y * gridSize);
            int topRightObj = CheckIfColliding(x * gridSize + gridSize, y * gridSize);
            int bottomLeftObj = CheckIfColliding(x * gridSize, y * gridSize + gridSize);
            int bottomRightObj = CheckIfColliding(x * gridSize + gridSize, y * gridSize + gridSize);

            if (topLeftObj == topRightObj && topLeftObj == bottomLeftObj && topLeftObj == bottomRightObj) {
                RenderPartOfFrame(x * gridSize, y * gridSize, gridSize, gridSize, topLeftObj);
            } else {
                RenderPartOfFrame(x * gridSize, y * gridSize, gridSize, gridSize, -1);
            }
        }
    }
}

//check if a ray going from the origin towards the x and y of the screen collides with an object and sends that objects index back
int Scene::CheckIfColliding(int x, int y) {
    Ray ray = camera->GetRay(x, y);
    int primitiveIndex = -3;
    IsColliding(ray, primitiveIndex);
    return primitiveIndex;
}

//shoot a ray and see if it collides with anything if so call RayOnHitEvent if not call GetSkyDome
Color Scene::ShootRay(Ray& ray, int index, int _primitiveIndex) {
    int primitiveIndex = _primitiveIndex;
    if (primitiveIndex != -3 || primitiveIndex == -2) {
        if (primitiveIndex == -2 || primitiveIndex != -1 && primitives[primitiveIndex]->RayIntersect(ray) || IsColliding(ray, primitiveIndex)) {
            if (primitiveIndex == -2) {
                return light->color;
            }
            return RayOnHitEvent(ray, index, primitiveIndex);
        }
    }
    return GetSkyDome(ray);
}

//check if after collision they ray sends back a color or gets reflected/refracted
Color Scene::RayOnHitEvent(Ray& ray, int index, int primitiveIndex) {
    Ray newRay = Ray();
    if (index < 10 && primitives[primitiveIndex]->material->specularity == 1) {
        Reflect(ray, newRay);
        return ShootRay(newRay, index + 1);
    }
    else if (index < 10 && primitives[primitiveIndex]->material->specularity == 0 && primitives[primitiveIndex]->material->refractionIndex == 0.0f) {
        return CalculateShadow(ray) * primitives[primitiveIndex]->material->GetColor(ray);
    }
    else if (index < 10 && primitives[primitiveIndex]->material->refractionIndex > 0.0f) {
        return RefractionReflectColor(ray, primitives[primitiveIndex]->material->refractionIndex, index, primitives[primitiveIndex]->material->absorb);
    }
    else {
        Reflect(ray, newRay);
        return primitives[primitiveIndex]->material->specularity * (ShootRay(newRay, index + 1)) +
            (1 - primitives[primitiveIndex]->material->specularity) * CalculateShadow(ray) * primitives[primitiveIndex]->material->GetColor(ray);
    }
}

//calculate the light color and strength to see how dark the collided area is
Color Scene::CalculateShadow(Ray& ray) {
    Point3 newRayOrigin = ray.collidedPoint + ray.collidedNormal * 0.001f;
    Matrix3x3 rotationY = IdentityMatrix3x3();
    Vector3 lightDir;
    if (ray.collidedRotation != 0) {
        rotationY = GetRotationMatrix(ray.collidedRotation, 'Y');
        newRayOrigin = rotationY * newRayOrigin;
    }
    lightDir = light->position - newRayOrigin;
    float dist = lightDir.Length();

    Ray shadowRay = Ray(newRayOrigin, lightDir / dist);
    shadowRay.t = dist;
    Color color = Color();

    float amountOfRays = 6;
    for (int j = 0; j < amountOfRays; j++) {
        shadowRay.direction = Normalize(light->GetLightDir(ray) - ray.collidedPoint);
        bool collided = IsObstructed(shadowRay);

        float lightStrength = light->GetLightStrength(dist, collided, ray, lightDir / dist);
        //std::cout << amountOfRays << std::endl;
        color += (light->color * lightStrength) / amountOfRays;
        shadowRay.t = dist;
    }
    return color;
}

//check if the ray collides with an object
bool Scene::IsColliding(Ray& ray, int& primitiveIndex) {
    bool collided = false;
    for (int i = 0; i < sizeof(primitives); i++) {
        if (primitives[i] == nullptr) break;
        if (primitives[i]->RayIntersect(ray)) {
            collided = true;
            primitiveIndex = i;
        }
    }
    if (light->IsColliding(ray)) {
        collided = true;
        primitiveIndex = -2;
    }
    return collided;
}

//check if an object is between the intersection point and the light source
bool Scene::IsObstructed(Ray& ray) {   
    for (int i = 0; i < sizeof(primitives); i++) {
        if (primitives[i] == nullptr) break;
        if (primitives[i]->RayIntersect(ray)) {
            if (primitives[i]->material->refractionIndex == 0.0f) {
                return true;
            }
        }
    }
    
    return false;
}

//if there is a skydome make a sky using the rays direction else return black
Color Scene::GetSkyDome(Ray& ray) {
    if (skyDome) {
        float t = 0.5f * (ray.direction.y + 1.0f);
        return (1 - t) * Vector3(1, 1, 1) + t * Vector3(0.5f, 0.7f, 1.0f);
    }
    else {
        return Color();
    }
    
}

//use the old ray to calculated the new rays direction and origin
void Scene::Reflect(const Ray& ray, Ray& newRay) {
    Ray tempRay = ray;
    if (ray.collidedRotation != 0) {
        tempRay = RotateRayY(ray, ray.collidedObjPos, ray.collidedRotation);
    }
    Vector3 origin = ray.collidedPoint + ray.collidedNormal * 0.0001f;
    Vector3 direction = tempRay.direction - (ray.collidedNormal * Dot(tempRay.direction, ray.collidedNormal) * 2);
    newRay = Ray(origin, Normalize(direction));
    if (ray.collidedRotation != 0) {
        newRay = RotateRayY(newRay, ray.collidedObjPos, -ray.collidedRotation);
    }
    
    
}

//calulate the new direction of the ray after refraction
Vector3 Scene::Refraction(const Ray& ray, float refractionIndex) {
    float dot = Dot(ray.direction, ray.collidedNormal);
    float cosi = Clamp(dot, -1, 1);
    float etai = 1, etat = refractionIndex;
    Vector3 n = ray.collidedNormal;

    if (cosi < 0) {
        cosi = -cosi;
    } else {
        Swap(etai, etat);
        n = -ray.collidedNormal;
    }

    float eta = etai / etat;
    float k = 1 - eta * eta * (1 - cosi * cosi);
    if (k < 0) {
        return Vector3();
    }
    return eta * ray.direction + (eta * cosi - sqrt(k)) * n;
}

//calculate how much of the object should reflect or refract
void Scene::Fresnel(const Ray& ray, float refractionIndex, float& kr) {
    float dot = Dot(ray.direction, ray.collidedNormal);
    float cosi = Clamp(dot, -1, 1);
    float etai = 1, etat = refractionIndex;
    
    if (cosi > 0) {
        Swap(etai, etat);
    }
    float sint = etai / etat * sqrtf(Max(0.0f, 1.0f - cosi * cosi));

    if (sint >= 1) {
        kr = 1;
    } else {
        float cost = sqrtf(Max(0.0f, 1.0f - sint * sint));
        cosi = fabsf(cosi);
        
        float rs = ((etat * cosi) - (etai * cost)) / ((etat * cosi) + (etai * cost));
        float rp = ((etai * cosi) - (etat * cost)) / ((etai * cosi) + (etat * cost));
        kr = (rs * rs + rp * rp) / 2;
    }
}

//combine fresnel, refraction and reflection to create a object that can be both reflective and refractive
Color Scene::RefractionReflectColor(const Ray& ray, float refractionIndex, int index, Color absorb) {
    Color refractColor = Color();

    float kr;
    Fresnel(ray, refractionIndex, kr);
    bool outside = Dot(ray.direction, ray.collidedNormal) < 0;
    Vector3 bias = 0.001f * ray.collidedNormal;
    if (kr < 1) {
        Vector3 rayDir = Normalize(Refraction(ray, refractionIndex));
        Point3 rayOrigin = outside ? ray.collidedPoint - bias : ray.collidedPoint + bias;
        Ray refractRay = Ray(rayOrigin, rayDir);
        refractColor = ShootRay(refractRay, index + 1);
        if (outside) {
            float raySub = (float)(int)refractRay.t;
            if (raySub > refractRay.t) raySub -= 1;
            refractColor = refractColor - (absorb * ((refractRay.t - raySub) * 10));
            //std::cout << ((refractRay.t - raySub) * 10) << std::endl;
            Clamp(refractColor.x, 0, 1);
            Clamp(refractColor.y, 0, 1);
            Clamp(refractColor.z, 0, 1);
        }
    }

    Ray reflectRay;
    Reflect(ray, reflectRay);
    reflectRay.origin = outside ? ray.collidedPoint + bias : ray.collidedPoint - bias;
    Color reflectColor = ShootRay(reflectRay, index + 1);
    return reflectColor * kr + refractColor * (1.0f - kr);
}
