#pragma once

class Primitive
{
public:
	Primitive(Point3 position, Mat::Material* material, float rotation = 0) : position(position), material(material), rotation(rotation) {}
	virtual bool RayIntersect(Ray& ray) = 0;
	virtual Vector3 RandomPointInObj() = 0;
	Point3 position;
	Mat::Material* material;
	bool isLight = false;
	float rotation;
};

