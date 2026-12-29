#pragma once
#include "../settings/content.hpp"

// The colour picker: one colour or a gradient. `b` is the control it belongs to; `changed` is called while it is edited.
namespace fluensia {
void OpenPicker(const Canvas& c, ImGuiID id, Box b, Paint& paint, std::function<void()> changed = {});
} // namespace fluensia
