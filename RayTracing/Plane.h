#pragma once

class Plane : public Primitive
{
public:
	Plane(Point3 position, Mat::Material* material, float width, float depth, Vector3 normal);
	bool RayIntersect(Ray& ray) override;
	Vector3 RandomPointInObj() override;
	Vector3 normal;
	float width;
	float depth;
};

