#include "core_controller.hpp"
#include <algorithm>
#include <cassert>
#include <chrono>
#include <ctime>
#include <filesystem>
#include <iostream>
#include <string>
#include <thread>

using namespace freenamp::backend;
using namespace std::chrono_literals;

namespace {

constexpr auto first_id = "jNQXAC9IVRw";
constexpr auto next_id = "djV11Xbc914";
constexpr auto bad_id = "badExample1";
constexpr auto delayed_id = "delayedAud1";
constexpr auto distant_id = "distantAud1";
constexpr auto first_stream = "https://audio.invalid/first";
constexpr auto next_stream = "https://audio.invalid/next";
constexpr auto compatible_stream = "https://audio.invalid/compatible";

int imitate_extractor(int argc, char** argv) {
    const std::string url = argv[argc - 1];
    if (url.find(bad_id) != std::string::npos) {
        std::cerr << "ERROR: [youtube] Video unavailable\n";
        return 1;
    }
    const bool delayed = url.find(delayed_id) != std::string::npos;
    if (delayed || url.find(distant_id) != std::string::npos) {
        std::cout << "{\"id\":\"" << (delayed ? delayed_id : distant_id)
                  << "\",\"title\":\"Delayed\",\"duration\":120,\"url\":\"" << next_stream
                  << "\",\"available_at\":" << std::time(nullptr) + (delayed ? 2 : 3600)
                  << ",\"http_headers\":{\"User-Agent\":\"Freenamp fixture\"}}\n";
        return 0;
    }
    std::this_thread::sleep_for(120ms);
    const bool first = url.find(first_id) != std::string::npos;
    const bool compatible = std::any_of(argv, argv + argc, [](const std::string& item) {
        return item.starts_with("139/") && item.find("[acodec^=mp4a]") != std::string::npos;
    });
    if (std::any_of(argv, argv + argc, [](const std::string& item) { return item == "-g"; })) {
        std::cout << (first ? first_stream : next_stream) << '\n';
    } else {
        std::cout << "{\"id\":\"" << (first ? first_id : next_id)
                  << "\",\"title\":\"Playable\",\"duration\":120,\"url\":\""
                  << (compatible ? compatible_stream : (first ? first_stream : next_stream))
                  << "\",\"http_headers\":{\"User-Agent\":\""
                  << (compatible ? "Freenamp AAC fixture" : "Freenamp fixture") << "\"}}\n";
    }
    return 0;
}

void settle(CoreController& core) {
    const auto deadline = std::chrono::steady_clock::now() + 5s;
    while (core.is_loading() && std::chrono::steady_clock::now() < deadline) {
        core.update();
        std::this_thread::sleep_for(10ms);
    }
    assert(!core.is_loading());
}

void test_stream_availability(const std::string& extractor) {
    // A stream is only handed over once YouTube accepts requests for it.
    YtResolver resolver(extractor);
    const auto requested_at = std::time(nullptr);
    const auto delayed = resolver.resolve_track_info(delayed_id);
    const auto resolved_at = std::chrono::duration<double>(std::chrono::system_clock::now().time_since_epoch()).count();
    assert(delayed && delayed->is_resolved && resolved_at >= static_cast<double>(requested_at + 2));

    // Closing the app interrupts the wait.
    std::thread closing([&resolver] {
        std::this_thread::sleep_for(1s);
        resolver.cancel_pending();
    });
    const auto started = std::chrono::steady_clock::now();
    const auto cancelled = resolver.resolve_track_info(distant_id);
    closing.join();
    assert(!cancelled && std::chrono::steady_clock::now() - started < 5s);
}

} // namespace

int main(int argc, char** argv) {
    if (argc > 1 && std::string(argv[1]) == "--ignore-config") return imitate_extractor(argc, argv);
    assert(argc == 2);
    test_stream_availability(argv[1]);
    CoreController core;
    core.get_resolver().set_ytdlp_path(argv[1]);

    const auto owner = std::this_thread::get_id();
    int events = 0;
    bool renewed = false;
    core.set_event_callback([&](const std::string& event) {
        assert(std::this_thread::get_id() == owner);
        ++events;
        // Observe the link when playback starts: the fixture host fails at once and recovery replaces it.
        const auto moved = core.get_playlist().get_track(1);
        if (event == "track_changed" && moved && moved->stream_url == first_stream) {
            assert(moved->http_headers.at("User-Agent") == "Freenamp fixture");
            renewed = true;
        }
    });

    core.add_url(first_id, false);
    core.add_url(next_id, false);
    settle(core);
    auto& playlist = core.get_playlist();
    assert(playlist.size() == 2 && playlist.get_track(0)->id == first_id);
    assert(playlist.get_track(1)->id == next_id);
    assert(playlist.get_track(0)->http_headers.at("User-Agent") == "Freenamp fixture");
    assert(core.get_state() == PlaybackState::Stopped);
    const auto compatible = core.get_resolver().resolve_track_info(first_id, true, false, AudioFormatPreference::CompatibleAac);
    assert(compatible && compatible->stream_url == compatible_stream);
    assert(compatible->http_headers.at("User-Agent") == "Freenamp AAC fixture");
    const auto preferred = core.get_resolver().resolve_track_info(first_id);
    assert(preferred && preferred->stream_url == first_stream);

    const auto added = playlist.add_track(*playlist.get_track(0));
    assert(added == 0 && playlist.size() == 2);
    core.add_url(bad_id, true);
    settle(core);
    assert(playlist.size() == 2 && core.get_status_text().find("indisponivel") != std::string::npos);

    // A legacy entry has a saved URL but no matching request headers.
    playlist.set_track_stream_url(0, "https://audio.invalid/legacy");
    core.play_track_index(0);
    playlist.move_track(1, 0);
    renewed = false;
    settle(core);
    assert(renewed);
    assert(playlist.get_track(0)->id == next_id && playlist.get_track(0)->stream_url == next_stream);
    core.stop();

    playlist.set_track_stream_url(1, "");
    core.play_track_index(1);
    core.play_track_index(0);
    std::this_thread::sleep_for(180ms);
    core.update();
    // The selected fixture URL may already have failed and entered recovery.
    assert(playlist.get_current_track()->id == next_id);
    assert(playlist.get_track(1)->stream_url.empty());

    core.play_track_index(1);
    core.stop();
    std::this_thread::sleep_for(180ms);
    core.update();
    assert(playlist.get_track(1)->stream_url.empty());
    assert(core.get_state() == PlaybackState::Stopped);
    assert(events > 0);

    core.play_track_index(1);
    core.shutdown();
    core.shutdown();
    assert(!core.is_loading());
}
