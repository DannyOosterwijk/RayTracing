#pragma once
class Light {
public:
	Light(Point3 position, Color color, float intensity) : position(position), color(color), intensity(intensity){}
	Point3 position;
	Color color;
	float intensity;

	virtual Vector3 GetLightDir(const Ray& ray) {
		Vector3 posDiff = position;
		return posDiff;
	}
	virtual bool IsColliding(Ray& ray) {
		return false;
	}
	virtual float GetLightStrength(const float& dist, const bool& collided, const Ray& ray, const Vector3& lightDir) {
		if (!collided) {
			float lightAngle = Dot(ray.collidedNormal, lightDir);
			float tempFlo = ((intensity / dist) - 1);
			 
			return Clamp(lightAngle, 0, 1) * Clamp(tempFlo, 0, 1);
		}
		else {
			return 0;
		}
	}
};

class DirectionalLight : public Light {
public:
	DirectionalLight(Point3 position, Color color, float intensity) : Light(position, color, intensity) {}

	Vector3 GetLightDir(const Ray& ray) override {
		return position;
	}
	float GetLightStrength(const float& dist, const bool& collided, const Ray& ray, const Vector3& lightDir) override {
		if (!collided) {
			return intensity;
		} else {
			return 0;
		}
	}
};

class ObjectLight : public Light {
public:
	Primitive* object;

	ObjectLight(Point3 position, Color color, float intensity, Primitive* object) : Light(position, color, intensity), object(object) {
		Color everageColor = (object->material->color / 2) + (color / 2);
		color = everageColor;
		object->material->color = everageColor;
		object->isLight = true;
	}

	Vector3 GetLightDir(const Ray& ray) override {
		return object->RandomPointInObj();
	}

	bool IsColliding(Ray& ray) override {
		return object->RayIntersect(ray);
	}

	float GetLightStrength(const float& dist, const bool& collided, const Ray& ray, const Vector3& lightDir) override {
		if (!collided) {
			float lightAngle = Dot(ray.collidedNormal, lightDir);
			float tempFlo = ((intensity / dist) - 1);

			return Clamp(lightAngle, 0, 1) * Clamp(tempFlo, 0, 1);
		}
		else {
			return 0;
		}
	}
};