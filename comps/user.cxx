#include <algorithm>
#include <ftxui/screen/color.hpp>
#include <utils.hxx>
#include <ftxui/component/app.hpp>
#include <ftxui/component/component_options.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/component/component.hpp>
#include <ftxui/component/event.hpp>
#include <ftxui/component/mouse.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/screen/box.hpp>
#include <string>
#include <user.hxx>
using namespace ftxui;

// wrapping input and label for user page
Component WrapInputUser(std::string title, Component comp){
    return Renderer(comp, [title, comp]{
        return hbox({
            emptyElement() | size(WIDTH, EQUAL, 1),
            hbox({
                text(title ) | xflex, // label
                // text(" : "),
                separator() | color(Color::GrayDark)
            }) | size(WIDTH, EQUAL, 15),
            comp->Render(), // input
            emptyElement() | size(WIDTH, EQUAL, 1),
        });
    });
};

// clearing temporary user data in memory
void clearFieldInput(UserContent *usercontent) {
    usercontent->add_user_ui.name.clear();
    usercontent->add_user_ui.email.clear();
    usercontent->add_user_ui.phoneNumber.clear();
    usercontent->add_user_ui.age.clear();
    usercontent->add_user_ui.genderSelected = 0;
    usercontent->add_user_ui.memberSelected = 0;
}

// page for add user 
Component addUser(UserContent *usercontent) {
    InputOption optionInputName;
    optionInputName.multiline = false;
    auto inputName = Input(&usercontent->add_user_ui.name, "anomali_cinema", optionInputName);
    inputName = WrapInputUser("Name", inputName);
    
    InputOption optioninputEmail;
    optioninputEmail.multiline = false;
    auto inputEmail = Input(&usercontent->add_user_ui.email, "anomali@gmail.com", optioninputEmail);
    inputEmail = WrapInputUser("Email", inputEmail);

    InputOption optionInputPhoneNumber;
    optionInputPhoneNumber.multiline = false;
    auto inputPhoneNumber = Input(&usercontent->add_user_ui.phoneNumber, "08xxxxxxxxxx", optionInputPhoneNumber);
    inputPhoneNumber |= CatchEvent([&](Event event) {
        return event.is_character() && !std::isdigit(event.character()[0]);
    });
    inputPhoneNumber |= CatchEvent([usercontent](Event event) {
        return event.is_character() && usercontent->add_user_ui.phoneNumber.length() >= 12;
    });
    inputPhoneNumber = WrapInputUser("Phone Number", inputPhoneNumber);

    
    InputOption optioninputAge;
    optioninputAge.multiline = false;
    auto inputAge = Input(&usercontent->add_user_ui.age, "00", optioninputAge);
    inputAge |= CatchEvent([&](Event event) {
        return event.is_character() && !std::isdigit(event.character()[0]);
    });
    inputAge |= CatchEvent([usercontent](Event event) {
        return event.is_character() && usercontent->add_user_ui.age.length() >= 2;
    });
    inputAge |= CatchEvent([usercontent](Event event) {
        return event.is_character() && usercontent->add_user_ui.age.length() < 1 && event.character()[0] == '0';
    });
    inputAge = WrapInputUser("Age", inputAge);

    auto genderBox = Radiobox(&usercontent->add_user_ui.listGender, &usercontent->add_user_ui.genderSelected);
    genderBox = WrapInputUser("Gender", genderBox);

    auto memberBox = Radiobox(&usercontent->add_user_ui.listMembership, &usercontent->add_user_ui.memberSelected);
    memberBox = WrapInputUser("Membership", memberBox);

    auto buttonEnter = SimpleButton("Add", true, true, color(Color::Green), &usercontent->add_user_ui.positionButtonEnter);
    auto buttonCancel = SimpleButton("Cancel", true, true, color(Color::Red), &usercontent->add_user_ui.positionButtonCancel);

    buttonCancel |= CatchEvent([usercontent](Event event){
        bool hovered = usercontent->add_user_ui.positionButtonCancel.Contain(event.mouse().x, event.mouse().y);
        if( 
            hovered &&
            event.is_mouse() && 
            event.mouse().button == Mouse::Left &&
            event.mouse().motion == Mouse::Pressed
        ) {
            usercontent->switchPage = false;
            // berhasil debug not found user pas udah habis
            // usercontent->userData[0].id_user = 0;
            clearFieldInput(usercontent);
            return true;
        }
        return false;
    });

    buttonEnter |= CatchEvent([usercontent](Event event){
        bool hovered = usercontent->add_user_ui.positionButtonEnter.Contain(event.mouse().x, event.mouse().y);
        if( 
            hovered &&
            event.is_mouse() && 
            event.mouse().button == Mouse::Left &&
            event.mouse().motion == Mouse::Pressed
        ) {
            if(
                usercontent->add_user_ui.age.empty() ||
                usercontent->add_user_ui.email.empty() ||
                usercontent->add_user_ui.name.empty() ||
                usercontent->add_user_ui.phoneNumber.empty() ||
                usercontent->add_user_ui.phoneNumber.length() < 12 
            ) return true;
            
            int index = usercontent->userData.size();
            int user_id = index + 1;
            
            usercontent->userData.push_back(DataUser{
                .id_user = user_id, 
                .name = usercontent->add_user_ui.name,  
                .genderSelected = usercontent->add_user_ui.genderSelected,
                .phoneNumber = usercontent->add_user_ui.phoneNumber,
                .age = usercontent->add_user_ui.age,
                .email = usercontent->add_user_ui.email, 
                .memberSelected = usercontent->add_user_ui.memberSelected
            });
            
            clearFieldInput(usercontent);
            usercontent->switchPage = false;
            return true;
        }
        return false;
    });

    auto container = Container::Vertical({
        inputName,
        genderBox,
        memberBox,
        inputPhoneNumber,
        inputAge,
        inputEmail,
        buttonEnter,
        buttonCancel,
    });

    auto render = Renderer(container, 
        [
        inputName,inputPhoneNumber,
        genderBox,inputEmail,
        buttonCancel,buttonEnter,
        memberBox,inputAge, usercontent
        ]{
        return vbox({
            center(text("ADD USER")) | xflex,
            separator() | color(Color::GrayDark),
            
            vbox({
                inputName->Render(),
                separator() | color(Color::GrayDark),
                genderBox->Render(),
                separator() | color(Color::GrayDark),
                inputPhoneNumber->Render(),
                separator() | color(Color::GrayDark),
                inputEmail->Render(),
                separator() | color(Color::GrayDark),
                inputAge->Render(),
                separator() | color(Color::GrayDark),
                memberBox->Render(),
            }) 
            | yflex
            | vscroll_indicator 
            | hscroll_indicator 
            | frame,
            
            separator() | color(Color::GrayDark),
            hbox({
                buttonCancel->Render(),
                buttonEnter->Render(),
            })
        }) | borderStyled(Color::GrayDark);
    });
    
    return render |= Maybe([usercontent] {return usercontent->switchPage;});
}

// function for update array element
void updContentUser(UserContent *usercontent) {
    usercontent->listUserElement.clear();
    for(int i = 0; i < usercontent->userData.size(); i++) {
        std::string gen = usercontent->userData[i].genderSelected == 0 ? "Lelaki" : "Perempuan";
        std::string member = usercontent->userData[i].memberSelected == 0 ? "Yes" : "No";
        usercontent->listUserElement.push_back(
            hbox({
                emptyElement() | size(WIDTH, EQUAL, 1),
                vbox({
                    text("ID            : " + std::to_string(usercontent->userData[i].id_user)),
                    text("Name          : " + usercontent->userData[i].name),
                    text("Gender        : " + gen),
                    text("Umur          : " + usercontent->userData[i].age),
                    text("No Handphone  : " + usercontent->userData[i].phoneNumber),
                    text("Email         : " + usercontent->userData[i].email),
                    text("Member        : " + member),
                }),
                emptyElement() | size(WIDTH, EQUAL, 1),
            }) 
        );
        usercontent->listUserElement.push_back(separator() | color(Color::GrayDark));
    }
}

// page for listing user group
Component listUser(UserContent *usercontent) {
    auto switchPage = SimpleButton("Add User", true, true, color(Color::Yellow), &usercontent->list_user_ui.positionAddUserButton);
    
    switchPage |= CatchEvent([usercontent](Event event){
        bool hovered = usercontent->list_user_ui.positionAddUserButton.Contain(event.mouse().x, event.mouse().y);
        if( 
            hovered &&
            event.is_mouse() && 
            event.mouse().button == Mouse::Left &&
            event.mouse().motion == Mouse::Pressed
        ) {
            usercontent->switchPage = true;
            return true;
        }
        return false;
    });
    
    auto container = Container::Vertical({
       switchPage, 
    });
    
    auto render = Renderer(container, [usercontent, switchPage]() {
        Element content;
        if(usercontent->userData.empty()){
            content = vcenter(text("No user yet") | center | bold) 
                | xflex ;
        }else{
            updContentUser(usercontent);
            content = vbox(std::move(usercontent->listUserElement)) 
                | focusPositionRelative(usercontent->list_user_ui.scrollX, usercontent->list_user_ui.scrollY)
                | vscroll_indicator 
                | hscroll_indicator 
                | frame
                | reflect(usercontent->list_user_ui.positionListUser)
                ;
        }
        return vbox({
            text("User Groups") | center,
            separator() | color(Color::GrayDark),
            content | yflex,
            separator() | color(Color::GrayDark),
            switchPage->Render()
        }) | borderStyled(Color::GrayDark);
    });
    render |= CatchEvent([usercontent](Event event){
        bool hovered = usercontent->list_user_ui.positionListUser.Contain(event.mouse().x, event.mouse().y);
        float scrollY = usercontent->list_user_ui.scrollY;
        float scrollX = usercontent->list_user_ui.scrollX;
        if(hovered && event.is_mouse()){
            if(event.mouse().button == Mouse::WheelDown) usercontent->list_user_ui.scrollY = std::min(1.0, scrollY + 0.05);
            if(event.mouse().button == Mouse::WheelUp) usercontent->list_user_ui.scrollY = std::max(0.0, scrollY - 0.05);
            if(event.mouse().button == Mouse::WheelLeft) usercontent->list_user_ui.scrollX = std::min(1.0, scrollX + 0.05);
            if(event.mouse().button == Mouse::WheelRight) usercontent->list_user_ui.scrollX = std::max(0.0, scrollX - 0.05);
            return true;
        }
        return false;
    });
    return render |= Maybe([usercontent] {return !usercontent->switchPage;});
}

// container for all page user
Component uiUser(UserContent *usercontent) {
    return Container::Stacked({
        listUser(usercontent),
        addUser(usercontent),
    });
}
