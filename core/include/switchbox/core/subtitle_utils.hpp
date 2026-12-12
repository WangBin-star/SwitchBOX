#pragma once

#include <algorithm>
#include <cctype>
#include <string>
#include <string_view>
#include <vector>

namespace switchbox::core {

// These are the text and bitmap subtitle formats that can be handed to mpv
// with the sub-add command.  Keep this list separate from the playable video
// extensions: a subtitle file must never become a browser media item.
inline const std::vector<std::string>& external_subtitle_extensions() {
    static const std::vector<std::string> extensions = {
        ".srt",
        ".ass",
        ".ssa",
        ".vtt",
        ".sub",
        ".smi",
        ".sami",
        ".mpl2",
        ".mpsub",
        ".jacosub",
        ".stl",
        ".ttml",
        ".dfxp",
        ".sup",
        ".idx",
    };
    return extensions;
}

inline std::string subtitle_ascii_lower(std::string value) {
    for (char& character : value) {
        const unsigned char unsigned_character = static_cast<unsigned char>(character);
        if (unsigned_character < 0x80) {
            character = static_cast<char>(std::tolower(unsigned_character));
        }
    }
    return value;
}

inline std::string subtitle_normalize_path(std::string value) {
    for (char& character : value) {
        if (character == '\\') {
            character = '/';
        }
    }

    while (!value.empty() && value.back() == '/') {
        value.pop_back();
    }
    return value;
}

inline std::string subtitle_file_name(std::string_view path) {
    const size_t separator = path.find_last_of("/\\");
    if (separator == std::string_view::npos) {
        return std::string(path);
    }
    return std::string(path.substr(separator + 1));
}

inline std::string subtitle_parent_path(std::string_view path) {
    const std::string normalized = subtitle_normalize_path(std::string(path));
    const size_t separator = normalized.find_last_of('/');
    if (separator == std::string::npos) {
        return {};
    }
    return normalized.substr(0, separator);
}

inline std::string subtitle_stem(std::string_view file_name) {
    const size_t extension_separator = file_name.find_last_of('.');
    if (extension_separator == std::string_view::npos || extension_separator == 0) {
        return std::string(file_name);
    }
    return std::string(file_name.substr(0, extension_separator));
}

inline std::string subtitle_extension(std::string_view file_name) {
    const size_t extension_separator = file_name.find_last_of('.');
    if (extension_separator == std::string_view::npos || extension_separator == 0) {
        return {};
    }
    return subtitle_ascii_lower(std::string(file_name.substr(extension_separator)));
}

inline bool is_external_subtitle_file(std::string_view path) {
    const std::string extension = subtitle_extension(subtitle_file_name(path));
    if (extension.empty()) {
        return false;
    }

    const auto& extensions = external_subtitle_extensions();
    return std::find(extensions.begin(), extensions.end(), extension) != extensions.end();
}

inline bool subtitle_file_is_in_same_directory(
    std::string_view video_path,
    std::string_view subtitle_path) {
    if (!is_external_subtitle_file(subtitle_path)) {
        return false;
    }

    // Directory components are case-sensitive on WebDAV and on some SMB
    // servers. Only subtitle filenames use case-insensitive matching.
    return subtitle_parent_path(video_path) == subtitle_parent_path(subtitle_path);
}

inline bool subtitle_suffix_token_is_qualifier(std::string_view token) {
    if (token.empty()) {
        return false;
    }

    const std::string lower = subtitle_ascii_lower(std::string(token));
    static constexpr std::string_view kKnownQualifiers[] = {
        "audio",
        "cc",
        "chs",
        "cht",
        "chinese",
        "default",
        "director",
        "dialog",
        "dub",
        "dual",
        "edition",
        "en",
        "eng",
        "english",
        "extended",
        "final",
        "fix",
        "fixed",
        "forced",
        "full",
        "french",
        "german",
        "h264",
        "h265",
        "hi",
        "jp",
        "jpn",
        "japanese",
        "korean",
        "kor",
        "multi",
        "中文",
        "简体",
        "简体中文",
        "official",
        "original",
        "proper",
        "repack",
        "remux",
        "rev",
        "russian",
        "de",
        "es",
        "fr",
        "it",
        "ja",
        "ko",
        "nl",
        "pl",
        "pt",
        "ru",
        "sv",
        "no",
        "da",
        "fi",
        "tr",
        "el",
        "he",
        "cs",
        "hu",
        "ro",
        "us",
        "gb",
        "uk",
        "au",
        "ca",
        "nz",
        "cn",
        "tw",
        "hk",
        "sg",
        "jp",
        "kr",
        "in",
        "br",
        "mx",
        "za",
        "ie",
        "at",
        "ch",
        "be",
        "cz",
        "ua",
        "il",
        "hans",
        "hant",
        "繁体",
        "繁体中文",
        "sign",
        "signs",
        "sdh",
        "sub",
        "subtitle",
        "subtitles",
        "spanish",
        "traditional",
        "uncut",
        "version",
        "webrip",
        "zh",
        "zho",
        "bluray",
        "x264",
        "x265",
    };
    for (const auto qualifier : kKnownQualifiers) {
        if (lower == qualifier) {
            return true;
        }
    }

    bool all_digits = !lower.empty();
    for (const unsigned char character : lower) {
        if (character >= 0x80 || std::isdigit(character) == 0) {
            all_digits = false;
            break;
        }
    }

    // ISO language/region codes, known release qualifiers, and common
    // resolution/version suffixes cover movie.zh.srt / movie.en-US.ass while
    // rejecting arbitrary suffixes that may be another video's title.
    if (all_digits && lower.size() <= 4) {
        return true;
    }
    if (lower.size() >= 2 && lower.front() == 'v') {
        return std::all_of(
            lower.begin() + 1,
            lower.end(),
            [](unsigned char character) {
                return std::isdigit(character) != 0;
            });
    }

    if (lower.size() >= 2 && lower.back() == 'p') {
        return std::all_of(
            lower.begin(),
            lower.end() - 1,
            [](unsigned char character) {
                return std::isdigit(character) != 0;
            });
    }

    return false;
}

inline bool subtitle_variant_suffix_is_qualified(std::string_view suffix) {
    const std::string normalized = subtitle_ascii_lower(std::string(suffix));
    if (normalized == "简体中文" || normalized == "繁体中文" || normalized == "简体" ||
        normalized == "繁体" || normalized == "中文") {
        return true;
    }

    size_t token_begin = 0;
    bool found_token = false;
    for (size_t index = 0; index <= normalized.size(); ++index) {
        const bool at_end = index == normalized.size();
        const unsigned char character = at_end ? 0 : static_cast<unsigned char>(normalized[index]);
        const bool delimiter = at_end || character == '.' || character == '_' || character == '-' ||
            character == ' ' || character == '[' || character == ']' || character == '(' ||
            character == ')' || character == '{' || character == '}';
        if (!delimiter) {
            continue;
        }

        if (index > token_begin) {
            found_token = true;
            if (!subtitle_suffix_token_is_qualifier(
                    std::string_view(normalized).substr(token_begin, index - token_begin))) {
                return false;
            }
        }
        token_begin = index + 1;
    }

    return found_token;
}

inline bool subtitle_file_matches_video(
    std::string_view video_path,
    std::string_view subtitle_path) {
    if (!subtitle_file_is_in_same_directory(video_path, subtitle_path)) {
        return false;
    }

    const std::string video_stem = subtitle_ascii_lower(subtitle_stem(subtitle_file_name(video_path)));
    const std::string subtitle_stem_value =
        subtitle_ascii_lower(subtitle_stem(subtitle_file_name(subtitle_path)));
    if (video_stem.empty() || subtitle_stem_value == video_stem) {
        return !video_stem.empty();
    }

    if (subtitle_stem_value.size() <= video_stem.size() ||
        subtitle_stem_value.compare(0, video_stem.size(), video_stem) != 0) {
        return false;
    }

    const char separator = subtitle_stem_value[video_stem.size()];
    if (separator != '.' && separator != '_' && separator != '-' && separator != ' ' &&
        separator != '[' && separator != '(' && separator != '{') {
        return false;
    }

    return subtitle_variant_suffix_is_qualified(
        std::string_view(subtitle_stem_value).substr(video_stem.size() + 1));
}

inline std::string external_subtitle_extensions_csv() {
    std::string result;
    for (const auto& extension : external_subtitle_extensions()) {
        if (!result.empty()) {
            result.push_back(',');
        }
        result += extension.substr(1);
    }
    return result;
}

}  // namespace switchbox::core
