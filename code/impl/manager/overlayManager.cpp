#include "manager/overlayManager.hpp"
#include "manager/shaderManager.hpp"
#include "graphics/scene.hpp"

#include "logs.hpp"

void LIA::OverlayManager::reset() {
	_data.clear();
}

void LIA::OverlayManager::pass(Scene* scene) {
	setScene(scene);
	for (OverlayData& overlay : _data) {
		passAt(overlay, overlay.position, overlay.rotation, overlay.scale);
	}
}

void LIA::OverlayManager::passAt(OverlayData& overlay, Position& position, Rotation& rotation, Scale& scale) {
	passAt(overlay.box, position, rotation, scale);
}

void LIA::OverlayManager::passLine(LIAV3 a, LIAV3 b, LIAV3 c, LIAV3 d) {
	if (_scene == nullptr) {
		LIA_error("Scene is null");
		return;
	}
	_scene->addLine(a, b, c, d);
}

void LIA::OverlayManager::passAt(BoundingBox box, Position& position, Rotation& rotation, Scale& scale) {
	if (_scene == nullptr) {
		LIA_error("Scene is null");
		return;
	}
	// scale
//	VECTORS::mul(box.a1, scale);
//	VECTORS::mul(box.b1, scale);
//	VECTORS::mul(box.c1, scale);
//	VECTORS::mul(box.d1, scale);

//	VECTORS::mul(box.a2, scale);
//	VECTORS::mul(box.b2, scale);
//	VECTORS::mul(box.c2, scale);
//	VECTORS::mul(box.d2, scale);

	//TODO rotate

	// move
	VECTORS::sum(box.a1, position);
	VECTORS::sum(box.b1, position);
	VECTORS::sum(box.c1, position);
	VECTORS::sum(box.d1, position);

	VECTORS::sum(box.a2, position);
	VECTORS::sum(box.b2, position);
	VECTORS::sum(box.c2, position);
	VECTORS::sum(box.d2, position);

	Color white = COLORS::white();
	_scene->addCubeWire(position, rotation, scale, white);
	
	Scale smallScale;
	VECTORS::setAll(smallScale, 0.5);
	Color yellow = COLORS::yellow();
	Position posA1;
	Position posB1;
	Position posC1;
	Position posD1;
	
	Position posA2;
	Position posB2;
	Position posC2;
	Position posD2;
	
	VECTORS::copy(posA1, box.a1);
	VECTORS::copy(posB1, box.b1);
	VECTORS::copy(posC1, box.c1);
	VECTORS::copy(posD1, box.d1);

	VECTORS::copy(posA2, box.a2);
	VECTORS::copy(posB2, box.b2);
	VECTORS::copy(posC2, box.c2);
	VECTORS::copy(posD2, box.d2);

	posA1.y = posA1.y - scale.y;
	posB1.y = posB1.y - scale.y;
	posC1.y = posC1.y - scale.y;
	posD1.y = posD1.y - scale.y;

	posA2.y = posA2.y - scale.y;
	posB2.y = posB2.y - scale.y;
	posC2.y = posC2.y - scale.y;
	posD2.y = posD2.y - scale.y;

	_scene->addCubeWire(posA1, smallScale, yellow);
	_scene->addCubeWire(posB1, smallScale, yellow);	
	_scene->addCubeWire(posC1, smallScale, yellow);	
	_scene->addCubeWire(posD1, smallScale, yellow);
	
	_scene->addCubeWire(posA2, smallScale, yellow);
	_scene->addCubeWire(posB2, smallScale, yellow);
	_scene->addCubeWire(posC2, smallScale, yellow);
	_scene->addCubeWire(posD2, smallScale, yellow);
}