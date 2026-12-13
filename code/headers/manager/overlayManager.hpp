#ifndef LIA_OVERLAY_MANAGER
#define LIA_OVERLAY_MANAGER
#include <vector>
#include <map>
#include <string>

#include "boundingBoxes/boundingBox.hpp"
#include "data/position.hpp"

namespace LIA {
	class ShaderManager;
	class Scene;
	class OverlayManager {
		public:
			struct OverlayData {
				BoundingBox box;
				Position position;
				Rotation rotation;
				Scale scale;
			};
		private:
			std::vector<OverlayData> _data;
			Scene* _scene;
		public:
			void setScene(Scene* scene) { _scene = scene; }
			void reset();
			void pass(Scene*);
			void passAt(OverlayData& object, Position& position, Rotation& rotation, Scale& scale);
			void passAt(BoundingBox object, Position& position, Rotation& rotation, Scale& scale);
			void passLine(LIAV3 a, LIAV3 b, LIAV3 c, LIAV3 d);
	};
}
#endif