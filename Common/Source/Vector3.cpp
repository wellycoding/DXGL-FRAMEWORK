#include "Vector3.h"
Vector3::Vector3() : x(0), y(0), z(0) {

}

Vector3::Vector3(float a, float b, float c) : x(a), y(b), z(c) {

}

Vector3::~Vector3() {

}

Vector3 Vector3::operator+(const Vector3& addedVect) const {
	return Vector3(x + addedVect.x, y + addedVect.y, z + addedVect.z);
}

Vector3 Vector3::operator-(const Vector3& subtractedVect) const {
	return Vector3(x - subtractedVect.x, y - subtractedVect.y, z - subtractedVect.z);
}

Vector3 Vector3::operator*(const Vector3& multipliedVect) const {
	return Vector3(x - multipliedVect.x, y - multipliedVect.y, z - multipliedVect.z);
}

Vector3 Vector3::operator/(const Vector3& dividedVect) const {
	return Vector3(x - dividedVect.x, y - dividedVect.y, z - dividedVect.z);
}