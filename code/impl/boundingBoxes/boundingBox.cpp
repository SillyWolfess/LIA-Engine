#include "boundingBoxes/boundingBox.hpp"
#include "math/Math.hpp"

void LIA::BB::applyPosRotScale(BoundingBox& box, LIAV3 position, LIAV3 rotation, LIAV3 scale) {
	VECTORS::mul(box.a1, scale);
	VECTORS::mul(box.b1, scale);
	VECTORS::mul(box.c1, scale);
	VECTORS::mul(box.d1, scale);

	VECTORS::mul(box.a2, scale);
	VECTORS::mul(box.b2, scale);
	VECTORS::mul(box.c2, scale);
	VECTORS::mul(box.d2, scale);

	rotate(box, rotation);

	VECTORS::sum(box.a1, position);
	VECTORS::sum(box.b1, position);
	VECTORS::sum(box.c1, position);
	VECTORS::sum(box.d1, position);

	VECTORS::sum(box.a2, position);
	VECTORS::sum(box.b2, position);
	VECTORS::sum(box.c2, position);
	VECTORS::sum(box.d2, position);

}

void LIA::BB::rotate(BoundingBox& box, LIAV3 angle) {
	rotate(box, box, angle);
}

LIA::BoundingBox LIA::BB::rotateNew(BoundingBox box, LIAV3 angle) {
	BoundingBox result;
	rotate(result, box, angle);
	return result;
}

LIA::BoundingBox LIA::BB::copy(BoundingBox origin) {
	BoundingBox box{};
	VECTORS::copy(box.a1, origin.a1);
	VECTORS::copy(box.b1, origin.b1);
	VECTORS::copy(box.c1, origin.c1);
	VECTORS::copy(box.d1, origin.d1);

	VECTORS::copy(box.a2, origin.a2);
	VECTORS::copy(box.b2, origin.b2);
	VECTORS::copy(box.c2, origin.c2);
	VECTORS::copy(box.d2, origin.d2);
	return box;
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