#include <Geode/Geode.hpp>
#include <Geode/modify/CCHttpClient.hpp>

#include <cstddef>
#include <string>

using namespace geode::prelude;

namespace {
constexpr char kGDPSBaseURL[] = "https://gdps23.5v.pl///////////////";
constexpr char kDatabasePrefix[] = "/database";
constexpr std::size_t kDatabasePrefixLength = sizeof(kDatabasePrefix) - 1;

std::string redirectToEditorGDPS(const char* rawURL) {
    if (!rawURL) return {};

    const std::string url(rawURL);
    const auto schemeEnd = url.find("://");
    if (schemeEnd == std::string::npos) return {};

    const auto authorityStart = schemeEnd + 3;
    const auto authorityEnd = url.find_first_of("/?#", authorityStart);
    const auto authority = url.substr(
        authorityStart,
        authorityEnd == std::string::npos ? std::string::npos : authorityEnd - authorityStart
    );

    if (authority != "www.boomlings.com" && authority != "boomlings.com") return {};
    if (authorityEnd == std::string::npos || url[authorityEnd] != '/') return {};

    const auto pathAndQuery = url.substr(authorityEnd);
    if (pathAndQuery.rfind(kDatabasePrefix, 0) != 0) return {};
    if (pathAndQuery.size() > kDatabasePrefixLength &&
        pathAndQuery[kDatabasePrefixLength] != '/' &&
        pathAndQuery[kDatabasePrefixLength] != '?' &&
        pathAndQuery[kDatabasePrefixLength] != '#') {
        return {};
    }

    std::string suffix = pathAndQuery.substr(kDatabasePrefixLength);
    std::string destination = kGDPSBaseURL;
    if (!suffix.empty() && suffix.front() == '/') {
        suffix.erase(0, 1);
    }
    destination += suffix;
    return destination;
}
}

class $modify(CCHttpClient) {
    void send(CCHttpRequest* request) {
        if (request) {
            const auto redirected = redirectToEditorGDPS(request->getUrl());
            if (!redirected.empty()) {
                request->setUrl(redirected.c_str());
            }
        }
        CCHttpClient::send(request);
    }
};
