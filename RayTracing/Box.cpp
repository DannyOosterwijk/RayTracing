#include "Precomp.h"

Box::Box(Point3 position, Mat::Material* material, Vector3 size, float rotation) : Primitive(position, material, rotation), size(size) {
	Vector3 half = size * 0.5f;
	boundMin = position - half;
	boundMax = position + half;
}

bool Box::RayIntersect(Ray& ray) {
	float tMin = 0, tMax = 0, tyMin = 0, tyMax = 0, tzMin = 0, tzMax = 0;

	Point3 newOrigin = ray.origin;
	Vector3 newDir = ray.direction;
	Ray newRay(ray.origin, ray.direction);

	//Rotate the ray to object space
	if (rotation != 0) {
		newRay = RotateRayY(ray, position, rotation);
		newDir = newRay.direction;
		newOrigin = newRay.origin;
	}

	Vector3 invDir = 1 / newDir;
	
	//Check if ray crosses te cube on the X Plane
	if (invDir.x >= 0) {
		tMin = (boundMin.x - newOrigin.x) * invDir.x;
		tMax = (boundMax.x - newOrigin.x) * invDir.x;
	}
	else {
		tMin = (boundMax.x - newOrigin.x) * invDir.x;
		tMax = (boundMin.x - newOrigin.x) * invDir.x;
	}

	//Check if ray crosses te cube on the Y Plane
	if (invDir.y >= 0) {
		tyMin = (boundMin.y - newOrigin.y) * invDir.y;
		tyMax = (boundMax.y - newOrigin.y) * invDir.y;
	}
	else {
		tyMin = (boundMax.y - newOrigin.y) * invDir.y;
		tyMax = (boundMin.y - newOrigin.y) * invDir.y;
	}

	//if (tyMin > tyMax) Swap(tyMin, tyMax);
	if(tMin > tyMax || tyMin > tMax)
		return false;

	if (tyMin > tMin)
		tMin = tyMin;

	if (tyMax < tMax)
		tMax = tyMax;

	//Check if ray crosses te cube on the Z Plane
	if (invDir.z >= 0) {
		tzMin = (boundMin.z - newOrigin.z) * invDir.z;
		tzMax = (boundMax.z - newOrigin.z) * invDir.z;
	}
	else {
		tzMin = (boundMax.z - newOrigin.z) * invDir.z;
		tzMax = (boundMin.z - newOrigin.z) * invDir.z;
	}

	//if (tzMin > tzMax) Swap(tzMin, tzMax);
	if (tMin > tzMax || tzMin > tMax)
		return false;

	if (tzMin > tMin)
		tMin = tzMin;
	
	if (tzMax < tMax)
		tMax = tzMax;

	//If ray succesfully collides with the cube, pass collision information to ray 
	if (tMin < ray.t && tMin > 0.001f) {
		if (newRay.at(tMin).y - 0.001f <= boundMax.y && newRay.at(tMin).y + 0.001f >= boundMin.y) {
			ray.t = tMin;
			ray.collidedPoint = newRay.at(tMin);
			ray.collidedRotation = rotation;
			ray.collidedNormal = Normalize(GetNormal(ray.collidedPoint - position));
			ray.collidedObjPos = position;
			return true;
		}
	}
	
	return false;
}

//Return a random Vector position located inside of the Object
Vector3 Box::RandomPointInObj() {
	Vector3 randomVec;
	Vector3 halfSize = size / 2;
	randomVec.x = Random(-halfSize.x, halfSize.x);
	randomVec.y = Random(-halfSize.y, halfSize.y);
	randomVec.z = Random(-halfSize.z, halfSize.z);
	//printf("%f, %f, %f\n", randomVec.x, randomVec.y, randomVec.z);
	return randomVec + position;
}

//Get Normal
Vector3 Box::GetNormal(Point3 intersectPoint) {
	
	Vector3 p = intersectPoint / size;
	Vector3 d = ((boundMin - boundMax) * 0.5f) / size;
	float bias = 1.0001f;

	return Vector3(
		float(int((p.x / abs(d.x)) * bias)),
		float(int((p.y / abs(d.y)) * bias)),
		float(int((p.z / abs(d.z)) * bias))
	);
}
