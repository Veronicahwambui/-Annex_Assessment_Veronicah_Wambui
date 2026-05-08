#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <curl/curl.h>
#include <nlohmann/json.hpp>

using json = nlohmann::json;
using namespace std;

static size_t WriteCallback(void *contents, size_t size, size_t nmemb, string *output) {
    output->append((char *)contents, size * nmemb);
    return size * nmemb;
}

string fetchPage(int page) {
    CURL *curl = curl_easy_init();
    string response;
    if (curl) {
        string url = "https://jsonmock.hackerrank.com/api/articles?page=" + to_string(page);
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
        curl_easy_perform(curl);
        curl_easy_cleanup(curl);
    }
    return response;
}

vector<string> topArticles(int limit) {
    struct Article {
        string name;
        int comments;
    };

    vector<Article> articles;

    // Fetch first page to get total_pages
    string firstResponse = fetchPage(1);
    json firstData = json::parse(firstResponse);
    int totalPages = firstData["total_pages"].get<int>();

    auto processPage = [&](const json &pageData) {
        for (const auto &item : pageData["data"]) {
            string name = "";
            if (!item["title"].is_null()) {
                name = item["title"].get<string>();
            } else if (!item["story_title"].is_null()) {
                name = item["story_title"].get<string>();
            } else {
                continue; // skip if both null
            }

            int comments = 0;
            if (!item["num_comments"].is_null()) {
                comments = item["num_comments"].get<int>();
            }

            articles.push_back({name, comments});
        }
    };

    processPage(firstData);

    for (int page = 2; page <= totalPages; page++) {
        string response = fetchPage(page);
        json pageData = json::parse(response);
        processPage(pageData);
    }

    // Sort: descending by comments, then alphabetically descending by name
    sort(articles.begin(), articles.end(), [](const Article &a, const Article &b) {
        if (a.comments != b.comments) return a.comments > b.comments;
        return a.name > b.name;
    });

    vector<string> result;
    int n = min((int)articles.size(), limit);
    for (int i = 0; i < n; i++) {
        result.push_back(articles[i].name);
    }
    return result;
}

int main() {
    int limit;
    cin >> limit;
    vector<string> result = topArticles(limit);
    for (const string &s : result) {
        cout << s << "\n";
    }
    return 0;
}
