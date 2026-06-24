#include "tasy_rendering_physics_debug.hpp"

#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace tasy {

	static Ogre::String ensure_color_material(uint32_t color) {
		Ogre::String name = std::to_string(color);
		if (!Ogre::MaterialManager::getSingleton().resourceExists(name, "tasy_engine_base_assets")) {
			Ogre::MaterialPtr mat = Ogre::MaterialManager::getSingleton().create(name, "tasy_engine_base_assets");
			const float r = ((color >> 16) & 0xFF) / 255.0f;
			const float g = ((color >> 8) & 0xFF) / 255.0f;
			const float b = (color & 0xFF) / 255.0f;
			mat->setSceneBlending(Ogre::SBT_TRANSPARENT_ALPHA);
			mat->setCullingMode(Ogre::CULL_NONE);
			mat->setDepthCheckEnabled(false);
			mat->setDiffuse(r, g, b, 1.0f);
			mat->setSelfIllumination(r, g, b);
		}
		return name;
	}

	void rendering_physics_debug::reset_gizmos(Ogre::SceneNode*) {}

	void rendering_physics_debug::draw_gizmos(Ogre::SceneManager* mng, Ogre::SceneNode* node, const physics_debug_data& data) {
		std::unordered_map<uint32_t, std::vector<const debug_data_line*>> by_color;
		for (const auto& line : data.debug_data_lines_buffer)
			by_color[line.color].push_back(&line);

		std::unordered_set<uint32_t> active;
		for (auto& [color, lines] : by_color) {
			active.insert(color);
			const size_t vcount = lines.size() * 2;

			auto it = batches.find(color);
			if (it == batches.end()) {
				Ogre::ManualObject* mo = mng->createManualObject();
				mo->setDynamic(true);
				node->attachObject(mo);
				batches[color] = { mo, 0 };
				it = batches.find(color);
			}

			ColorBatch& b = it->second;
			if (vcount > b.allocated) {
				b.mo->clear();
				b.mo->estimateVertexCount(static_cast<Ogre::uint32>(vcount));
				b.mo->begin(ensure_color_material(color), Ogre::RenderOperation::OT_LINE_LIST, "tasy_engine_base_assets");
				b.allocated = vcount;
			} else {
				b.mo->beginUpdate(0);
			}

			for (const auto* line : lines) {
				b.mo->position(line->pos0.x(), line->pos0.y(), line->pos0.z());
				b.mo->position(line->pos1.x(), line->pos1.y(), line->pos1.z());
			}
			b.mo->end();
		}

		for (auto& [color, b] : batches)
			b.mo->setVisible(active.count(color) > 0);
	}
}
