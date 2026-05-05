vector<string> topArticles(int limit) {
    using json = nlohmann::json;

    auto fetch = [](const string& url) -> string {
        CURL* curl = curl_easy_init();
        string response;

        if (curl) {
            curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
            curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION,
                +[](void* contents, size_t size, size_t nmemb, string* s) -> size_t {
                    size_t len = size * nmemb;
                    s->append((char*)contents, len);
                    return len;
                });
            curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
            curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
            curl_easy_perform(curl);
            curl_easy_cleanup(curl);
        }

        return response;
    };

    struct Article {
        string name;
        int comments;
    };

    vector<Article> all;
    int page =1, total_pages = 1;

    while (page <= total_pages) {
        string url = "https://jsonmock.hackerrank.com/api/articles?page=" + to_string(page);
        string res = fetch(url);

        if (res.empty()) break;

        json data = json::parse(res);

        total_pages = data["total_pages"].get<int>();

        for (auto& item : data["data"]) {
            string title = item["title"].is_null() ? "" : item["title"].get<string>();
            string story_title = item["story_title"].is_null() ? "" : item["story_title"].get<string>();

            string name;
            if (!title.empty()) name = title;
            else if (!story_title.empty()) name = story_title;
            else continue;

            int comments = 0;
            if (!item["num_comments"].is_null())
                comments = item["num_comments"].get<int>();

            all.push_back({name, comments});
        }

        page++;
    }

    
    sort(all.begin(), all.end(), [](const Article& a, const Article& b) {
        if (a.comments != b.comments)
            return a.comments > b.comments;
        return a.name > b.name;
    });

    vector<string> result;
    for (int i = 0; i < min(limit, (int)all.size()); i++) {
        result.push_back(all[i].name);
    }

    return result;
}