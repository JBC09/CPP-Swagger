//
// Created by chanbin on 25. 7. 29.
//
// 라이브러리 개발 정찬빈

#ifndef CLONESWAGGER_H
#define CLONESWAGGER_H

#pragma execution_character_set("utf-8")

#include <memory>
#include <fstream>
#include <string>
#include <mutex>
#include <nlohmann/json.hpp>
#include <regex>


#define OBJECT_REGISTER(Class, ...) NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Class, __VA_ARGS__)

#define SWAGGER_START(path, title) CloneSwagger::getInstance()->startSwagger(path, title)
#define SWAGGER_TAGS(tag) CloneSwagger::getInstance()->apiTags(tag)
#define SWAGGER_METHOD(method, path, summary, description) CloneSwagger::getInstance()->addMethod(method, path, summary, description)
#define SWAGGER_REQUEST_DTO(dto) CloneSwagger::getInstance()->requestDtoBody(dto)
#define SWAGGER_RESPONSE_DTO_STATUS(dto, statusCode) CloneSwagger::getInstance()->responseDtoBody(dto, statusCode)
#define SWAGGER_RESPONSE_STATUS(statusCode) CloneSwagger::getInstance()->responseDtoBody(statusCode)
#define SWAGGER_SAVE() CloneSwagger::getInstance()->saveEnd()

using json = nlohmann::json;

class CloneSwagger
{
private:
    static std::unique_ptr<CloneSwagger> instance;
    bool opening = false;
    std::ofstream file;
    static std::mutex mutex;

    CloneSwagger() = default;

public:
    ~CloneSwagger();

    CloneSwagger(const CloneSwagger &) = delete;

    CloneSwagger &operator=(const CloneSwagger &) = delete;

    CloneSwagger(CloneSwagger &&) = delete;

    CloneSwagger &operator=(CloneSwagger &&) = delete;

    // Singleton
    static CloneSwagger *getInstance();

    // Swagger Utilly

    void replaceAll(std::string &str, const std::string &from, const std::string &to);

    json renameKeys(const json &j, const std::regex &pattern = std::regex("^get([A-Za-z0-9_]+)\\(\\)$"));

    void startSwagger(const std::string &path, const std::string &title);

    void saveEnd();

    void writeSwaggerLikeCss(std::ostream &file);

    // Swagger API
    void addMethod(const std::string &method, const std::string &url, const std::string &title,
                   std::string description);

    void apiTags(const std::string &title);

    template<typename T>
    void requestDtoBody(const T obj)
    {
        std::string jsonStr;
        jsonStr = renameKeys(obj).dump(4, ' ');

        file << "<div class=\"swagger-endpoint-content\">\n";
        file << "<h3>Request <br>Example Value [application/json]</h3>\n";
        file << "    <div class=\"swagger-endpoint-json\">";
        file << "<pre><code>\n"
                << jsonStr << "</pre></code>\n</div>\n";
        file << "<button onclick='console.log( "+jsonStr +" )' class='swagger-button'>Try It</button>\n";
        file << "</div>" << std::endl;
    };


    void responseDtoBody(int statusCode = 200)
    {
        file << "<div class=\"swagger-endpoint-content\">\n";
        file << "<h3>Response <br>Example Value<span class='swagger-endpoint-status-span status" +
                std::to_string((statusCode / 100)) + "'>Status Code : " + std::to_string(statusCode) + "</span></h3>\n";
        file << "    <div class=\"swagger-endpoint-json\">";
        file << "<pre><code>\n"
                << "{}" << "</pre></code>\n</div>\n";
        file << "</div>" << std::endl;
    };

    template<typename T>
    void responseDtoBody(const T obj, int statusCode = 200)
    {
        std::string jsonStr;
        jsonStr = renameKeys(obj).dump(4, ' ');

        file << "<div class=\"swagger-endpoint-content\">\n";
        file << "<h3>Response <br>Example Value<span class='swagger-endpoint-status-span status" +
                std::to_string((statusCode / 100)) + "'>Status Code : " + std::to_string(statusCode) + "</span></h3>\n";
        file << "    <div class=\"swagger-endpoint-json\">";
        file << "<pre><code>\n"
                << jsonStr << "</pre></code>\n</div>\n";
        file << "</div>" << std::endl;
    };
};


#endif //CLONESWAGGER_H
