#pragma once

#include <string>
#include <vector>
#include <optional>
#include <future>
#include <unordered_map>
#include <mutex>
#include <map>
#include <atomic>
#include <functional>

namespace freenamp::backend {

struct TrackMetadata {
    std::string id;
    std::string title;
    std::string uploader;
    int duration_seconds = 0;
    std::string stream_url;      // Direct Opus/AAC CDN URL
    bool is_resolved = false;     // True if stream_url is resolved and valid
    std::string original_url;   // Original video URL or YouTube ID
    std::map<std::string, std::string> http_headers;
};

struct PlaylistMetadata {
    std::string id;
    std::string title;
    std::string uploader;
    std::vector<TrackMetadata> tracks;
};

enum class UrlType {
    SingleVideo,
    Playlist,
    Unknown
};

enum class AudioFormatPreference { Best, CompatibleAac };

class YtResolver {
public:
    explicit YtResolver(std::string ytdlp_path = "compile/bin/yt-dlp.exe");
    ~YtResolver() = default;

    // Detect if input is a playlist, single video, or unknown
    static UrlType detect_url_type(const std::string& input);

    // Format duration helper (e.g. 215 seconds -> "3:35" or "03:35")
    static std::string format_duration(int total_seconds);

    // Sanitize and clean URL (removes Ctrl+V artifacts, spaces, extracts valid URL)
    static std::string sanitize_url(const std::string& input);

    // Check if YouTube CDN stream URL is expired (via expire= timestamp)
    static bool is_stream_url_expired(const std::string& stream_url);

    // Synchronous resolution methods
    std::optional<TrackMetadata> resolve_track_info(const std::string& url_or_id, bool fetch_stream_url = true,
                                                    bool refresh = false,
                                                    AudioFormatPreference format = AudioFormatPreference::Best);
    std::optional<std::string> resolve_stream_url(const std::string& video_id_or_url);
    std::optional<PlaylistMetadata> resolve_playlist(const std::string& playlist_url);

    // Asynchronous resolution (non-blocking for UI)
    std::future<std::optional<TrackMetadata>> resolve_track_info_async(std::string url_or_id, bool fetch_stream_url = true);
    std::future<std::optional<std::string>> resolve_stream_url_async(std::string video_id_or_url);
    std::future<std::optional<PlaylistMetadata>> resolve_playlist_async(std::string playlist_url);

    // Cache management
    void clear_cache();
    void remove_from_cache(const std::string& id_or_url);
    bool has_cached_stream_url(const std::string& id) const;
    std::optional<std::string> get_cached_stream_url(const std::string& id) const;
    bool save_cache_to_file(const std::string& filepath) const;
    bool load_cache_from_file(const std::string& filepath);

    const std::string& get_ytdlp_path() const { return m_ytdlp_path; }
    void set_ytdlp_path(const std::string& path) { m_ytdlp_path = path; }

    // Version & update checking
    static std::string get_compiled_version();
    static std::string get_compiled_hash();
    std::string get_local_version() const;
    std::string fetch_remote_latest_version(bool master_channel = false) const;
    static bool is_version_newer(const std::string& candidate, const std::string& baseline);
    bool check_for_update() const;
    bool update_ytdlp_binary();
    std::string get_last_error() const;
    void cancel_pending() noexcept { m_cancelled.store(true); }
    void run_while_idle(const std::function<void()>& task) const;

private:
    std::string m_ytdlp_path;

    mutable std::mutex m_cache_mutex;
    mutable std::mutex m_process_mutex; // Garantia estrita de processo único yt-dlp
    std::atomic<bool> m_cancelled{false};
    std::unordered_map<std::string, std::string> m_stream_url_cache; // id -> stream_url
    std::unordered_map<std::string, TrackMetadata> m_metadata_cache;  // id -> TrackMetadata

    std::string run_extractor(const std::vector<std::string>& args) const;
    void wait_until_available(double available_at) const;
};

} // namespace freenamp::backend
