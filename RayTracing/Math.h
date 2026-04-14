#pragma once

inline float Clamp(float& v, float lowest, float highest) {
	if (v < lowest) v = lowest;
	else if (v > highest) v = highest;
	return v;
}

inline void Swap(float& v1, float& v2) {
	float temp = v1;
	v1 = v2;
	v2 = temp;
}

inline float Max(float max, float v) {
	if (v < max) return max;
	return v;
}

//i got this from stackoverflow and it was made my maxpm
inline float Random(float Min, float Max) {
	return ((float(rand()) / float(RAND_MAX)) * (Max - Min)) + Min;
}