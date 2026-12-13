#include "boundingBoxes/boundingBox.hpp"
#include "math/Math.hpp"

void LIA::BB::rotate(BoundingBox& box, LIAV3 angle) {
	rotate(box, box, angle);
}

LIA::BoundingBox LIA::BB::rotateNew(BoundingBox box, LIAV3 angle) {
	BoundingBox result;
	rotate(result, box, angle);
	return result;
}

void LIA::BB::rotate(BoundingBox& box, BoundingBox origin, LIAV3 angle) {
	VECTORS::copy(box.a1, origin.a1);
	VECTORS::copy(box.b1, origin.b1);
	VECTORS::copy(box.c1, origin.c1);
	VECTORS::copy(box.d1, origin.d1);

	VECTORS::copy(box.a2, origin.a2);
	VECTORS::copy(box.b2, origin.b2);
	VECTORS::copy(box.c2, origin.c2);
	VECTORS::copy(box.d2, origin.d2);

	Math::rotate(box.a1, angle);
	Math::rotate(box.b1, angle);
	Math::rotate(box.c1, angle);
	Math::rotate(box.d1, angle);

	Math::rotate(box.a2, angle);
	Math::rotate(box.b2, angle);
	Math::rotate(box.c2, angle);
	Math::rotate(box.d2, angle);
}