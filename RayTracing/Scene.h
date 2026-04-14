#pragma once
class Scene
{
public:
	Scene(Primitive* primitives[], Light* lights, Camera* camera, bool skydome);


	void RenderPartOfFrame(int startX = 0, int startY = 0, int width = SCRWIDTH, int height = SCRHEIGHT, int colObjIndex = -1);

	void RenderFrame();

	void RenderFrameUsingGrid();

	int CheckIfColliding(int x, int y);

	Color ShootRay(Ray& ray, int index, int primitiveIndex = -1);
	Color RayOnHitEvent(Ray& ray, int index, int _primitiveIndex);
	Color CalculateShadow(Ray& ray);

	bool IsColliding(Ray& ray, int& primitiveIndex);
	bool IsObstructed(Ray& ray);
	Color GetSkyDome(Ray& ray);

	void Reflect(const Ray& ray, Ray& newRay);

	Vector3 Refraction(const Ray& ray, float refractionIndex);

	void Fresnel(const Ray& ray, float refractionIndex, float& kr);
	Color RefractionReflectColor(const Ray& ray, float refractionIndex, int index, Color absorb);
	

	Primitive* primitives[100]{};

	Light* light;
	Camera* camera;
	Uint32* pixels;
	bool skyDome;
};

