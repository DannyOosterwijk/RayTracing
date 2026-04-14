#pragma once

class Sphere : public Primitive
{
public:
	Sphere(Point3 position, Mat::Material* material, float radius);
	bool RayIntersect(Ray& ray) override;
	Vector3 RandomPointInObj() override;
	float radius;
	float radiusSquare;
};

