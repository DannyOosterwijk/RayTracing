#pragma once

class Vector3
{
public:
	float x, y, z;
	Vector3(float x = 0.0f, float y = 0.0f, float z = 0.0f) : x(x), y(y), z(z) {}

	float Length() {
		return sqrt(LengthSquared());
	}
	float LengthSquared() {
		return x * x + y * y + z * z;
	}

	// operators //
	Vector3 operator-() const {
		return Vector3(-x, -y, -z);
	}
	Vector3& operator+=(const Vector3 other) {
		x += other.x;
		y += other.y;
		z += other.z;
		return *this;
	}
	Vector3& operator-=(const Vector3 other) {
		x -= other.x;
		y -= other.y;
		z -= other.z;
		return *this;
	}
	Vector3& operator*=(const float v) {
		x *= v;
		y *= v;
		z *= v;
		return *this;
	}
	Vector3& operator*=(const Vector3 v) {
		x *= v.x;
		y *= v.y;
		z *= v.z;
		return *this;
	}
	Vector3& operator/=(const float v) {
		return  *this *= (1 / v);
	}
};

using Point3 = Vector3;
using Color = Vector3;

// inline operators //
inline std::ostream& operator<<(std::ostream& out, const Vector3& v) {
	return out << v.x << ',' << v.y << ',' << v.z;
}
inline bool operator==(const Vector3& fst, const Vector3& snd) {
	if (fst.x == snd.x && fst.y == snd.y && fst.z == snd.z) return true;
	else false;
}
inline bool operator!=(const Vector3& fst, const Vector3& snd) {
	if (fst.x != snd.x || fst.y != snd.y || fst.z != snd.z) return true;
	else false;
}
inline Vector3 operator+(const Vector3& fst, const Vector3& snd) {
	return Vector3(fst.x + snd.x, fst.y + snd.y, fst.z + snd.z);
}
inline Vector3 operator-(const Vector3& fst, const Vector3& snd) {
	return Vector3(fst.x - snd.x, fst.y - snd.y, fst.z - snd.z);
}
inline Vector3 operator*(const Vector3& fst, const Vector3& snd) {
	return Vector3(fst.x * snd.x, fst.y * snd.y, fst.z * snd.z);
}
inline Vector3 operator*(float v, const Vector3& vec) {
	return Vector3(v * vec.x, v * vec.y, v * vec.z);
}
inline Vector3 operator*(const Vector3& vec, float v) {
	return Vector3(v * vec.x, v * vec.y, v * vec.z);
}
inline Vector3 operator/(const Vector3& vec, float v) {
	return vec * (1.0f / v);
}
inline Vector3 operator/(float v, const Vector3& vec) {
	Vector3 vector = Vector3();
	vector.x = v / vec.x;
	vector.y = v / vec.y;
	vector.z = v / vec.z;
	if (vec.x == 0 || vec.y == 0 || vec.z == 0) {
		int i = 0;
	}
	return vector;
}
inline Vector3 operator/(const Vector3& v1, const Vector3& v2) {
	
	return Vector3(v1.x / v2.x, v1.y / v2.y, v1.z / v2.z);
}
inline float Dot(const Vector3& fst, const Vector3& snd) {
	return fst.x * snd.x + fst.y * snd.y + fst.z * snd.z;
}
inline Vector3 Cross(const Vector3& fst, const Vector3 snd) {
	return Vector3(fst.y * snd.z - fst.z * snd.y,
				   fst.z * snd.x - fst.x * snd.z,
				   fst.x * snd.y - fst.y * snd.x);
}
inline Vector3 Normalize(Vector3 v) {
	return v / v.Length();
}

//made by some called andrew-lukasik for unity C# but i changed it so it worked with my code
inline bool IsCBetweenAB(Point3 A, Point3 B, Point3 C) {
	return Dot(Normalize(B - A), Normalize(C - B)) < 0.0f && Dot(Normalize(A - B), Normalize(C - A)) < 0.0f;
}

inline Vector3 expV(Vector3 v) {
	return Vector3(exp(v.x), exp(v.y), exp(v.z));
}