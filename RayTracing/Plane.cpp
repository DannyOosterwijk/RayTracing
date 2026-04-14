#include "Precomp.h"

Plane::Plane(Point3 position, Mat::Material* material, float width, float depth, Vector3 normal) : Primitive(position, material) {
	this->depth = depth;
	this->width = width;
	this->normal = normal;
}
//check if the ray is colliding with this object and set the pixel color to the objects color if there is collision and this collision is the closest so far
bool Plane::RayIntersect(Ray& ray) {
	float denom = Dot(normal, ray.direction);
	if (abs(denom) > 0.0001f) {//check if the ray is going throught the plane
		float t = Dot(position - ray.origin, normal) / denom;//check the distance the ray has to travel
		if (t > 0) {
			if (t < ray.t) {
				//check if the ray has to return its color or black to make a checker pattern
				Vector3 collidedPoint = ray.at(t);
				if (collidedPoint.x > position.x - width / 2 && collidedPoint.x < position.x + width / 2 && collidedPoint.z > position.z - depth / 2 && collidedPoint.z < position.z + depth / 2) {
					ray.collidedNormal = normal;
					ray.collidedPoint = collidedPoint;
					ray.collidedRotation = rotation;
					ray.collidedObjPos = position;
					ray.t = t;
					return true;
				}
			}
		}
	}
	return false;
}

Vector3 Plane::RandomPointInObj() {
	Vector3 randomVec;
	float halfWidth = width / 2;
	float halfDepth = depth / 2;
	randomVec.x = Random(-halfWidth, halfWidth);
	randomVec.y = 0;
	randomVec.z = Random(-halfDepth, halfDepth);
	return randomVec + position;
}
