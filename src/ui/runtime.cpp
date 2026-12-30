#include "ui/runtime.h"

#include <algorithm>
#include <vector>

namespace vexa::ui_runtime
{
namespace
{
std::vector<detail::animation_bucket_base*>& animation_buckets()
{
    static std::vector<detail::animation_bucket_base*> buckets;
    return buckets;
}
}

void detail::register_animation_bucket(animation_bucket_base* bucket)
{
    if (!bucket)
        return;

    auto& buckets = animation_buckets();
    if (std::find(buckets.begin(), buckets.end(), bucket) == buckets.end())
        buckets.push_back(bucket);
}

void collect_animation_states(int max_unused_frames)
{
    if (!ImGui::GetCurrentContext() || max_unused_frames < 0)
        return;

    static int last_collection_frame = -1;
    const int current_frame = ImGui::GetFrameCount();
    if (last_collection_frame >= 0 && current_frame >= last_collection_frame &&
        current_frame - last_collection_frame < 120)
        return;

    last_collection_frame = current_frame;
    for (detail::animation_bucket_base* bucket : animation_buckets())
        bucket->collect(current_frame, max_unused_frames);
}

void clear_animation_states() noexcept
{
    for (detail::animation_bucket_base* bucket : animation_buckets())
        bucket->clear();
}
}
