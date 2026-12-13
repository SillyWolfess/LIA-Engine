#ifndef LIA_BOUNDING_BOX_HPP
#define LIA_BOUNDING_BOX_HPP
#include "./../data/liaV.hpp"

namespace LIA {
	///     d2-----c2
	///    /|      /|
	///   a2------b2|
	///   | d1----|-c1
	///   |/      |/
	///   a1------b1
	struct BoundingBox {
		LIAV3 a1;
		LIAV3 b1;
		LIAV3 c1;
		LIAV3 d1;

		LIAV3 a2;
		LIAV3 b2;
		LIAV3 c2;
		LIAV3 d2;
	};

	namespace BB {
		BoundingBox copy(BoundingBox origin);
		void rotate(BoundingBox&, BoundingBox, LIAV3);
		void rotate(BoundingBox&, LIAV3);
		BoundingBox rotateNew(BoundingBox, LIAV3);
		void applyPosRotScale(BoundingBox&, LIAV3 position, LIAV3 rotation, LIAV3 scale);
	};
}
#endif