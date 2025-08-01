#include <iostream>
#include <vector>
#include "CloneSwagger.h"

struct ab
{
    std::string name;

    ab(std::string _name) : name(_name){};

    std::string getName() const { return name; }
};

class StudentDto {
private:
    std::string name;
    int grade;
    double gpa;
    std::vector<std::string> subjects;
    ab abc;

public:
    StudentDto(std::string name, int grade, double gpa, std::vector<std::string> subjects)
    : name(std::move(name)), grade(grade), gpa(gpa), subjects(std::move(subjects)), abc("ab") {}

    std::string getName() const { return name; }
    int getGrade() const { return grade; }
    double getGpa() const { return gpa; }
    std::vector<std::string> getSubjects() const  { return subjects; }
    ab getAb() const { return abc; }
};

OBJECT_REGISTER(ab, getName());
OBJECT_REGISTER(StudentDto, getName(), getGrade(), getGpa(), getSubjects(), getAb());

int main() {
    SWAGGER_START("D:/", "DeckBuilder");
// 유저 관련 API
SWAGGER_TAGS("User");

// 유저 등록 API
SWAGGER_METHOD("POST", "/v1/users1", "유저 등록 API", "신규 유저를 등록합니다. 이름, 학년, 평점, 수강 과목 정보를 포함합니다.");
SWAGGER_REQUEST_DTO(StudentDto("Kim Minji", 2, 4.2, {"Data Structures", "Operating Systems"}));
SWAGGER_RESPONSE_DTO_STATUS(StudentDto("Kim Minji", 2, 4.2, {"Data Structures", "Operating Systems"}), 200);

// 유저 정보 수정 API
SWAGGER_METHOD("PUT", "/v1/users1", "유저 정보 수정 API", "기존 유저의 정보를 수정합니다.");
SWAGGER_REQUEST_DTO(StudentDto("Park Jisoo", 3, 3.8, {"Computer Networks", "Algorithms"}));
SWAGGER_RESPONSE_DTO_STATUS(StudentDto("Park Jisoo", 3, 3.8, {"Computer Networks", "Algorithms"}), 200);

// 캐시 관련 API
SWAGGER_TAGS("Cash");

// 유저 삭제 API
SWAGGER_METHOD("DELETE", "/v1/user12s1", "유저 삭제 API", "지정한 유저를 삭제합니다. 유저 ID 필요.");
SWAGGER_REQUEST_DTO(StudentDto("Lee Hojun", 1, 3.0, {"Intro to CS"}));
SWAGGER_RESPONSE_DTO_STATUS(StudentDto("Lee Hojun", 1, 3.0, {"Intro to CS"}), 204); // No content

// 유저 조회 API
SWAGGER_METHOD("GET", "/v1/user12s1", "유저 목록 조회 API", "등록된 모든 유저 목록을 조회합니다.");
SWAGGER_REQUEST_DTO(StudentDto("Request body 없음", 0, 0.0, {})); // GET에서는 보통 request body 없음
SWAGGER_RESPONSE_DTO_STATUS(StudentDto("Choi Seunghyun", 4, 4.5, {"AI", "ML", "Deep Learning"}), 200);
SWAGGER_RESPONSE_DTO_STATUS(StudentDto("Not Found", 0, 0.0, {}), 404);

    SWAGGER_SAVE();
    return 0;
}