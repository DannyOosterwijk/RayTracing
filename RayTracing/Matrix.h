#pragma once

class Matrix3x3 {
public:
	Matrix3x3() { for (int i = 0; i < 9; i++) this->values[i] = 0.0f; }
	Matrix3x3(float values[9]) { for (int i = 0; i < 9; i++) this->values[i] = values[i]; }

	float values[9];

	Matrix3x3& operator*=(float v) {
		for (int i = 0; i < 9; i++) values[i] *= v;
		return *this;
	}
	Matrix3x3 operator-() const {
		float result[9];
		for (int i = 0; i < 9; i++) result[i] = -values[i];
		return Matrix3x3(result);
	}
};

class IdentityMatrix3x3 : public Matrix3x3 {
public:
	IdentityMatrix3x3() {
		float val[9] = {
			1, 0, 0,
			0, 1, 0,
			0, 0, 1
		};
		for (int i = 0; i < 9; i++) this->values[i] = val[i];
	}
};

inline Matrix3x3 operator*(Matrix3x3 v1, Matrix3x3 v2) {
	float result[9];
	for (int y = 0; y < 3; y++) {
		for (int x = 0; x < 3; x++) {
			result[y * 3 + x] = v1.values[y * 3 + 0] * v2.values[x + 0] + v1.values[y * 3 + 1] * v2.values[x + 3] + v1.values[y * 3 + 2] * v2.values[x + 6];
		}
	}
	return Matrix3x3(result);
}

inline Vector3 operator*(const Vector3& v, const Matrix3x3& m) {
	return Vector3(m.values[0] * v.x + m.values[3] * v.y + m.values[6] * v.z,
		m.values[1] * v.x + m.values[4] * v.y + m.values[7] * v.z,
		m.values[2] * v.x + m.values[5] * v.y + m.values[8] * v.z);
}

inline Vector3 operator*(const Matrix3x3& m, const Vector3& v) {
	return Vector3(m.values[0] * v.x + m.values[1] * v.y + m.values[2] * v.z,
		m.values[3] * v.x + m.values[4] * v.y + m.values[5] * v.z,
		m.values[6] * v.x + m.values[7] * v.y + m.values[8] * v.z);
}

inline Matrix3x3 GetRotationMatrix(float Degrees, char axis) {
	float angle = Degrees * (3.1415f / 180);
	Matrix3x3 result;

	if (axis == 'X') {
		float rot[9] = {
			1, 0, 0,
			0, cos(angle), sin(angle),
			0, -sin(angle), cos(angle)
		};
		result = Matrix3x3(rot);
	}
	else if (axis == 'Y') {
		float rot[9] = {
			cos(angle), 0, -sin(angle),
			0, 1, 0,
			sin(angle), 0, cos(angle)
		};
		result = Matrix3x3(rot);
	}
	else if (axis == 'Z') {
		float rot[9] = {
			cos(angle), sin(angle), 0,
			-sin(angle), cos(angle), 0,
			0, 0, 1
		};
		result = Matrix3x3(rot);
	}
	else {
		std::cout << "Axis for rotation not found" << std::endl;
	}
	return result;
}

//rotate the ray around the Y axis in the objects space and give back the newly rotated ray
inline Ray RotateRayY(const Ray& ray, Point3 objPos, float Degrees) {
	Matrix3x3 rot = GetRotationMatrix(Degrees, 'Y');
	return Ray(rot.values * (ray.origin - objPos) + objPos, Normalize(rot.values * ray.direction));
}