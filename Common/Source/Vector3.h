#pragma once
struct Vector3 {
	float x, y, z;
	Vector3();
	Vector3(float a, float b, float c);
	~Vector3();

	Vector3 operator+(const Vector3& addedVect) const;
	Vector3 operator-(const Vector3& subtractedVect) const;
	Vector3 operator*(const Vector3& multipliedVect) const;
	Vector3 operator/(const Vector3& dividedVect) const;
};
