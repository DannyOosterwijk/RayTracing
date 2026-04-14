#include "Precomp.h"

Sphere::Sphere(Point3 position, Mat::Material* material, float radius) : Primitive(position, material) {
	this->radius = radius;
	radiusSquare = radius * radius;
}
//check if the ray is colliding with this object and set the pixel color to the objects color if there is collision and this collision is the closest so far
bool Sphere::RayIntersect(Ray& ray) {
	// analytic sphere intersection //
	float a = Dot(ray.direction, ray.direction);
	float b = Dot(ray.direction, ray.origin - position) * 2.0f;
	float c = Dot(ray.origin - position, ray.origin - position) - radiusSquare;

	float p1;
	float p2;
	float root = (b * b) - (4.0f * a * c);
	if (root < 0) return false;
	else if (root == 0) p1 = p2 = -0.5f * b / a;
	else {
		float q = (b > 0) ? -0.5f * (b + sqrt(root)) : -0.5f * (b - sqrt(root));
		p1 = q / a;
		p2 = c / q;
	}
	
	if (p1 > p2) {
		Swap(p1, p2);
	}
	if (p1 < 0.0f) {
		p1 = p2;
		if (p1 < 0.0f) {
			return false;
		}
	}
	if (p1 < ray.t && p1 > 0) {
		ray.collidedNormal = Normalize(ray.at(p1) - position);
		ray.collidedPoint = ray.at(p1);
		ray.collidedRotation = rotation;
		ray.collidedObjPos = position;
		ray.t = p1;
		return true;
	}
	return false;
}

Vector3 Sphere::RandomPointInObj() {
	Vector3 randomVec;
	while (true) {
		randomVec.x = Random(-radius, radius);
		randomVec.y = Random(-radius, radius);
		randomVec.z = Random(-radius, radius);
		if (randomVec.Length() < radius) break;
	}
	return randomVec + position;
}
