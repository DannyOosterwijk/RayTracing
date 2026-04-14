#pragma once


class Ray {
public:
	Point3 origin;
	Vector3 direction;
	float t = 99999.0f;

	Vector3 collidedNormal;
	Point3 collidedPoint;
	float collidedRotation = 0.0f;
	Point3 collidedObjPos;


	Ray() {};
	Ray(const Point3& origin, const Vector3& direction) : origin(origin), direction(direction){}

	Point3 at(float t) const {
		return origin + t * direction;
	}
};