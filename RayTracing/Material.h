#pragma once
namespace Mat {

	class Material {
	public:
		Material() : color(Color(0, 0, 0)), specularity(0), seeThrough(false), refractionIndex(0), absorb(Color()){};
		Material(Color color, float specularity = 0, bool seeThrough = false, float refractionIndex = 0, Color absorb = Color()) : color(color), specularity(specularity), seeThrough(seeThrough), refractionIndex(refractionIndex), absorb(absorb) {};
		virtual Color GetColor(const Ray& ray) { return color; }
		Color color;
		float specularity;
		bool seeThrough;
		float refractionIndex;
		Color absorb;
	};

	class Polished : public Material {
	public:
		//Polished(Color color, float specularity = 0, bool seeThrough = false) : Material(color, specularity, seeThrough) {};
	};

	class Checker : public Material {
	public:
		Checker(Color color, Color color2, float specularity = 0, bool seeThrough = false, float refractionIndex = 0) : Material(color, specularity, seeThrough, refractionIndex), color2(color2) {};
		Color color2;
		
		Color GetColor(const Ray& ray) override {
			//check if the ray has to return its color or black to make a checker pattern
			Vector3 collidedPoint = ray.collidedPoint;
			if (((int)(collidedPoint.x + 5000) + (int)collidedPoint.z + 5000) % 2 == 0) {
				return color;
			}
			else {
				return color2;
			}
		}
	};
}