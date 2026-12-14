#pragma  once
#include <ftxui/component/app.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/screen/box.hpp>
#include <string>
#include <vector>


typedef struct {
    int id_user;
    std::string name;
    int genderSelected;
    std::string phoneNumber;
    std::string age;
    std::string email;
    int memberSelected;
}DataUser;

typedef struct {
    float scrollX;
    float scrollY;
    ftxui::Box positionAddUserButton;
    ftxui::Box positionListUser;
}ListUserUi;

typedef struct {
    float scrollX;
    float scrollY;
    ftxui::Box positionButtonEnter;
    ftxui::Box positionButtonCancel;
    // ftxui::Box positionAddUser;
    std::string name;
    std::string phoneNumber;
    std::string age;
    std::string email;
    int genderSelected;
    int memberSelected;
    std::vector<std::string> listGender;
    std::vector<std::string> listMembership;
}AddUserUi;

typedef struct {
    bool switchPage;
    ftxui::Elements listUserElement;
    ListUserUi list_user_ui;
    AddUserUi add_user_ui;
    std::vector<DataUser> userData;
}UserContent;

ftxui::Component uiUser(UserContent *usercontent);