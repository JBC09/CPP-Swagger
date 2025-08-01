// Created by chanbin on 25. 7. 29.
//

#include "CloneSwagger.h"
#include <algorithm>
#include <vector>
#include <string>
#include <cctype>
#include <chrono>

std::unique_ptr<CloneSwagger> CloneSwagger::instance = nullptr;
std::mutex CloneSwagger::mutex = std::mutex();


CloneSwagger::~CloneSwagger()
{
    saveEnd();
}

CloneSwagger *CloneSwagger::getInstance()
{
    std::lock_guard<std::mutex> lock(mutex);
    if (instance == nullptr)
    {
        instance.reset(new CloneSwagger());
    }
    return instance.get();
}


json CloneSwagger::renameKeys(const json &j, const std::regex &pattern)
{
    if (j.is_object())
    {
        json result = json::object();
        for (auto &[key, value]: j.items())
        {
            std::smatch match;
            std::string newKey = key;
            if (regex_match(key, match, pattern))
            {
                newKey = match[1];
                newKey[0] = std::tolower(newKey[0]);
            }
            // 재귀호출로 하위 json 키들도 변경
            if (value.is_object() || value.is_array())
            {
                result[newKey] = renameKeys(value, pattern);
            } else
            {
                result[newKey] = value;
            }
        }
        return result;
    } else if (j.is_array())
    {
        json result = json::array();
        for (auto &el: j)
        {
            if (el.is_object() || el.is_array())
            {
                result.push_back(renameKeys(el, pattern));
            } else
            {
                result.push_back(el);
            }
        }
        return result;
    } else
    {
        return j;
    }
}

void CloneSwagger::addMethod(const std::string &method, const std::string &url, const std::string &title,
                             std::string description)
{
    std::string lowerString, upperMethod;
    lowerString.resize(method.size());
    upperMethod.resize(method.size());

    std::transform(method.begin(), method.end(), lowerString.begin(), ::tolower);
    std::transform(method.begin(), method.end(), upperMethod.begin(), ::toupper);

    replaceAll(description, "\n", "</br>");

    if (opening)
    {
        file << "</div>" << std::endl;
    }

    file << "<input type='checkbox' id=method-" << (lowerString + url) << ">\n" << std::endl;
    file << "<div class=\"swagger-list-item method-" << lowerString <<
            "\">" << std::endl;
    file << "<label for=method-" << (lowerString + url) << "><div class=\"swagger-endpoint-header\">" << std::endl;
    file << "<span class=\"swagger-method method-" << lowerString << "\">" << upperMethod << "</span>" << std::endl;
    file << "<span class=\"swagger-path\">" << url << "</span>" << std::endl;
    file << "<span class=\"swagger-path\">" << title << "</span>" << std::endl;
    file << "</div></label>" << std::endl;
    file << "<div class=\"swagger-endpoint-content\">" << std::endl;
    file << "<h3>" << "Description" << "</h3><br>" << std::endl;
    file << "<div class=\"swagger-endpoint-description\">" << description << "</div>" << std::endl;
    file << "</div>" << std::endl;

    opening = true;
}

void CloneSwagger::startSwagger(const std::string &path, const std::string &title)
{
    file.open(path + title + "Swagger.html", std::ios::out);
    writeSwaggerLikeCss(file);
    file << "<div class=\"swagger-container\"> " << std::endl;
    file << "<h1 class='swagger-header'>" + title + " Api Documentation</h1>" << std::endl;
}

void CloneSwagger::apiTags(const std::string &title)
{
    if (opening)
    {
        file << "</div>" << std::endl;
        opening = false;
    }

    file << "<h1 class='swagger-header'>" + title + "</h1>" << std::endl;
}

void CloneSwagger::saveEnd()
{
    if (file.is_open())
    {
        if (opening)
        {
            file << "</div></div>" << std::endl;
        } else
        {
            file << "</div>" << std::endl;
        }
        file.close();
    }
}

void CloneSwagger::replaceAll(std::string &str, const std::string &from, const std::string &to)
{
    size_t start_pos = 0;
    while ((start_pos = str.find(from, start_pos)) != std::string::npos)
    {
        str.replace(start_pos, from.length(), to);
        start_pos += to.length();
    }
}


// 스타일 시트
void CloneSwagger::writeSwaggerLikeCss(std::ostream &file)
{
    file <<
            "<style>"
            "@import url('https://fonts.googleapis.com/css2?family=Inter:wght@300;400;500;600;700&display=swap');\n"

            "* {\n"
            "  margin: 0;\n"
            "  padding: 0;\n"
            "  box-sizing: border-box;\n"
            "}\n"

            "body {\n"
            "  font-family: 'Inter', system-ui, -apple-system, sans-serif;\n"
            "  background: linear-gradient(135deg, #f8fafc 0%, #e2e8f0 100%);\n"
            "  min-height: 100vh;\n"
            "  padding: 30px;\n"
            "  color: #0f172a;\n"
            "  line-height: 1.6;\n"
            "}\n"

            "/* 전체 컨테이너 */\n"
            ".swagger-container {\n"
            "  max-width: 1100px;\n"
            "  margin: 0 auto;\n"
            "  background: rgba(255, 255, 255, 0.95);\n"
            "  backdrop-filter: blur(20px);\n"
            "  border-radius: 20px;\n"
            "  padding: 30px 40px 40px;\n"
            "  box-shadow: 0 25px 50px -12px rgba(0, 0, 0, 0.08), 0 0 0 1px rgba(255, 255, 255, 0.5);\n"
            "  border: 1px solid rgba(255, 255, 255, 0.2);\n"
            "}\n"

            "/* 헤더 타이틀 */\n"
            ".swagger-header {\n"
            "  border-bottom: 2px solid #f1f5f9;\n"
            "  padding-bottom: 15px;\n"
            "  margin-top: 18px;\n"
            "  margin-bottom: 24px;\n"
            "  position: relative;\n"
            "}\n"


            ".swagger-header::after {\n"
            "  content: '';\n"
            "  display: inline-block;\n"
            "  position: absolute;\n"
            "  bottom: -2px;\n"
            "  left: 0;\n"
            "  width: 80px;\n"
            "  height: 1px;\n"
            "  background: linear-gradient(90deg, #6366f1, #8b5cf6);\n"
            "  border-radius: 1px;\n"
            "  transition: 0.35s;\n"
            "}\n"

            ".swagger-header:hover::after {\n"
            "  width: 233px;\n}"

            ".swagger-title {\n"
            "  font-size: 2.5rem;\n"
            "  font-weight: 700;\n"
            "  background: linear-gradient(135deg, #6366f1 0%, #8b5cf6 100%);\n"
            "  -webkit-background-clip: text;\n"
            "  -webkit-text-fill-color: transparent;\n"
            "  background-clip: text;\n"
            "  margin-bottom: 8px;\n"
            "}\n"

            ".swagger-info {\n"
            "  font-size: 16px;\n"
            "  color: #64748b;\n"
            "  font-weight: 400;\n"
            "}\n"

            "/* API 리스트 섹션 */\n"
            ".swagger-list {\n"
            "  list-style: none;\n"
            "  display: flex;\n"
            "  flex-direction: column;\n"
            "  gap: 16px;\n"
            "}\n"

            ".swagger-list-item {\n"
            "  border: 1px solid #e2e8f0;\n"
            "  border-radius: 12px;\n"
            "  overflow: hidden;\n"
            "  box-shadow: 0 4px 6px -1px rgba(0, 0, 0, 0.05);\n"
            "  transition: all 0.3s cubic-bezier(0.4, 0, 0.2, 1);\n"
            "  background: white;\n"
            "  margin-bottom: 8px;\n"
            "}\n"

            ".swagger-list-item:hover {\n"
            "  box-shadow: 0 20px 25px -5px rgba(0, 0, 0, 0.1), 0 10px 10px -5px rgba(0, 0, 0, 0.04);\n"
            "  transform: translateY(-2px);\n"
            "  border-color: #cbd5e1;\n"
            "}\n"

            "/* 각 엔드포인트 헤더 */\n"
            ".swagger-endpoint-header {\n"
            "  padding: 20px 24px;\n"
            "  display: flex;\n"
            "  align-items: center;\n"
            "  cursor: pointer;\n"
            "  transition: all 0.2s ease;\n"
            "  position: relative;\n"
            "}\n"

            ".swagger-endpoint-status-span {\n"
            "  padding: 6px 13px;\n"
            "  margin-left: 12px;\n"
            "  font-weight: 500;\n"
            "  background-color: #f8fafc;\n"
            "  border-bottom: 1px solid #e2e8f0;\n"
            "  border-radius: 8px;\n"
            "}\n"

            ".swagger-endpoint-status-span.status2 {\n"
            "  background-color: #22c55e;\n"
            "  color: #ffffff;\n"
            "}\n"
            "\n"
            ".swagger-endpoint-status-span.status3 {\n"
            "  background-color: #3b82f6;\n"
            "  color: #ffffff;\n"
            "}\n"
            "\n"
            ".swagger-endpoint-status-span.status4 {\n"
            "  background-color: #ef4444;\n"
            "  color: #ffffff;\n"
            "}\n"
            "\n"
            ".swagger-endpoint-status-span.status5 {\n"
            "  background-color: #f59e0b;\n"
            "  color: #000000;\n"
            "}\n";

    file <<
            ".swagger-method {\n"
            "  font-weight: 600;\n"
            "  color: white;\n"
            "  padding: 8px 16px;\n"
            "  border-radius: 8px;\n"
            "  font-size: 13px;\n"
            "  margin-right: 16px;\n"
            "  text-transform: uppercase;\n"
            "  min-width: 70px;\n"
            "  text-align: center;\n"
            "  user-select: none;\n"
            "  letter-spacing: 0.5px;\n"
            "  box-shadow: 0 2px 4px rgba(0, 0, 0, 0.1);\n"
            "}\n"

            ".method-get { \n"
            "  background: linear-gradient(135deg, #00d2b4 0%, #00b8a9 100%);\n"
            "  border: 1px solid #00a895;\n"
            "}\n"
            ".method-post { \n"
            "  background: linear-gradient(135deg, #6e8efb 0%, #4a6cf7 100%);\n"
            "  border: 1px solid #3a5ce4;\n"
            "}\n"
            ".method-put { \n"
            "  background: linear-gradient(135deg, #ffb347 0%, #ff9a3f 100%);\n"
            "  border: 1px solid #ff8c33;\n"
            "}\n"
            ".method-delete { \n"
            "  background: linear-gradient(135deg, #ff6b6b 0%, #ff5252 100%);\n"
            "  border: 1px solid #ff3d3d;\n"
            "}\n"

            ".method-get { \n"
            "  background: linear-gradient(135deg, #61affe 0%, #4a8bfc 100%);\n"
            "  border: 1px solid #3a7bd5;\n"
            "}\n"
            ".method-post { \n"
            "  background: linear-gradient(135deg, #49cc90 0%, #2fbf78 100%);\n"
            "  border: 1px solid #1e9f63;\n"
            "}\n"
            ".method-put { \n"
            "  background: linear-gradient(135deg, #fca130 0%, #fb8c00 100%);\n"
            "  border: 1px solid #e57f00;\n"
            "}\n"
            ".method-delete { \n"
            "  background: linear-gradient(135deg, #f93e3e 0%, #e53935 100%);\n"
            "  border: 1px solid #d32f2f;\n"
            "}\n"

            ".swagger-path {\n"
            "  font-size: 16px;\n"
            "  font-weight: 500;\n"
            "  color: white;\n"
            "  user-select: text;\n"
            "  margin-right: 15px;\n"
            "}\n"

            ".swagger-description {\n"
            "  color: #6b7280;\n"
            "  font-size: 14px;\n"
            "  margin-left: auto;\n"
            "  font-weight: 400;\n"
            "}\n"

            "/* 엔드포인트 상세 컨텐츠 */\n"
            ".swagger-endpoint-content {\n"
            "  padding: 0;\n"
            "  font-size: 14px;\n"
            "  color: #374151;\n"
            "  max-height: 0;\n"
            "  overflow: hidden;\n"
            "  opacity: 0;\n"
            "  border-top: 1px solid transparent;\n"
            "  transition: all 0.4s cubic-bezier(0.4, 0, 0.2, 1);\n"
            "  background: linear-gradient(to bottom, #fafbfc, #ffffff);\n"
            "}\n"

            ".swagger-endpoint-content pre {\n"
            "  width: 100%;\n"
            "  background: linear-gradient(135deg, #1e293b 0%, #0f172a 100%);\n"
            "  color: #e2e8f0;\n"
            "  padding: 20px;\n"
            "  border: none;\n"
            "  border-radius: 12px;\n"
            "  font-family: 'JetBrains Mono', 'Fira Code', Consolas, monospace;\n"
            "  font-size: 14px;\n"
            "  box-shadow: inset 0 2px 4px rgba(0, 0, 0, 0.2), 0 4px 6px rgba(0, 0, 0, 0.1);\n"
            "  outline: none;\n"
            "  transition: all 0.3s ease;\n"
            "  letter-spacing: 0.3px;\n"
            "  line-height: 1.5;\n"
            "  margin: 16px 0;\n"
            "}\n"

            ".swagger-endpoint-content pre:focus {\n"
            "  box-shadow: inset 0 2px 4px rgba(0, 0, 0, 0.2), 0 0 0 3px rgba(99, 102, 241, 0.1);\n"
            "  background: linear-gradient(135deg, #334155 0%, #1e293b 100%);\n"
            "}\n"

            "input[type='checkbox'] {\n"
            "  display: none;\n"
            "}\n"

            "input[type='checkbox']:checked + .swagger-list-item .swagger-endpoint-content {\n"
            "  border-top: 1px solid #e2e8f0;\n"
            "  max-height: 2000px;\n"
            "  opacity: 1;\n"
            "  padding: 24px;\n"
            "}\n"

            "/* 섹션 헤더 */\n"
            ".section-header {\n"
            "  font-size: 18px;\n"
            "  font-weight: 600;\n"
            "  color: #1f2937;\n"
            "  margin: 20px 0 12px 0;\n"
            "  padding-bottom: 8px;\n"
            "  border-bottom: 2px solid #f3f4f6;\n"
            "}\n"

            "/* 요청, 응답 박스 스타일 */\n"
            ".swagger-request, .swagger-response {\n"
            "  background: linear-gradient(135deg, #f8fafc 0%, #f1f5f9 100%);\n"
            "  border: 1px solid #cbd5e1;\n"
            "  border-radius: 10px;\n"
            "  padding: 20px;\n"
            "  font-family: 'JetBrains Mono', monospace;\n"
            "  overflow-x: auto;\n"
            "  margin: 12px 0;\n"
            "  white-space: pre-wrap;\n"
            "  box-shadow: inset 0 1px 2px rgba(0, 0, 0, 0.05);\n"
            "}\n"

            ".swagger-button {\n"
            "  background: linear-gradient(135deg, #3b82f6 0%, #2563eb 100%);\n"
            "  border: none;\n"
            "  color: white;\n"
            "  padding: 12px 24px;\n"
            "  font-size: 14px;\n"
            "  font-weight: 500;\n"
            "  border-radius: 10px;\n"
            "  cursor: pointer;\n"
            "  transition: all 0.3s cubic-bezier(0.4, 0, 0.2, 1);\n"
            "  margin-top: 16px;\n"
            "  box-shadow: 0 4px 6px -1px rgba(0, 0, 0, 0.1);\n"
            "}\n"

            ".swagger-button:hover {\n"
            "  background: linear-gradient(135deg, #2563eb 0%, #1d4ed8 100%);\n"
            "  transform: translateY(-1px);\n"
            "  box-shadow: 0 8px 15px -3px rgba(0, 0, 0, 0.15);\n"
            "}\n"

            "@media (max-width: 768px) {\n"
            "  .swagger-container {\n"
            "    margin: 10px;\n"
            "    padding: 20px;\n"
            "    border-radius: 16px;\n"
            "  }\n"
            "  \n"
            "  .swagger-title {\n"
            "    font-size: 2rem;\n"
            "  }\n"
            "  \n"
            "  .swagger-endpoint-header {\n"
            "    padding: 16px;\n"
            "    flex-wrap: wrap;\n"
            "  }\n"
            "  \n"
            "  .swagger-method {\n"
            "    margin-bottom: 8px;\n"
            "  }\n"
            "}\n"

            "/* 다크모드 지원 */\n"
            "@media (prefers-color-scheme: dark) {\n"
            "  body {\n"
            "    background: linear-gradient(135deg, #0f172a 0%, #1e293b 100%);\n"
            "    color: #e2e8f0;\n"
            "  }\n"
            "  \n"
            "  .swagger-container {\n"
            "    background: rgba(30, 41, 59, 0.95);\n"
            "    border-color: rgba(71, 85, 105, 0.3);\n"
            "  }\n"
            "  \n"
            "  .swagger-list-item {\n"
            "    background: #1e293b;\n"
            "    border-color: #334155;\n"
            "  }\n"
            "}\n"
            "</style>";
}
