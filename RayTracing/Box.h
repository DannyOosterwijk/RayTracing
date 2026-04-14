#pragma once

class Box : public Primitive
{
public:
	Box(Point3 position, Mat::Material* material, Vector3 size, float rotation = 0);
	bool RayIntersect(Ray& ray) override;
	Vector3 RandomPointInObj() override;

	Vector3 size;
private:
	Vector3 GetNormal(Point3 intersectpoint);
	Vector3 boundMax;
	Vector3 boundMin;
};

