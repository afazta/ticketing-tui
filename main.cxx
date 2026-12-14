#include "bills.hxx"
#include "menu.hxx"
#include <ftxui/component/event.hpp>
#include <ftxui/component/mouse.hpp>
#include <ftxui/screen/color.hpp>
#include <ftxui/screen/terminal.hpp>
#include <functional>  // for function
#include <user.hxx>
#include <utils.hxx>
#include <ftxui/ftxui.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/component/component.hpp>
#include <ftxui/component/app.hpp>
using namespace std;
using namespace ftxui;


int main() {
    DataBioskopUI dataBioskop = {
        .scrollX = 0, .scrollY = 0, .useSort = false
    };
    if(readingBioskopFile(&dataBioskop) == 0) return -1;

    auto screen = App::Fullscreen();
    auto title = Renderer([] {
        return vbox({
            text("CINEMA VVIP") | center | size(HEIGHT, EQUAL, 3) | bold | blink,
        }) | size(HEIGHT, EQUAL, 3) | borderStyled(Color::GrayDark);
    });

    UserContent userContent = {
        .switchPage = false,
        .list_user_ui = {
            .scrollX = 0.0, .scrollY = 0.0
        },
        .add_user_ui = {
            .scrollX = 0.0, .scrollY = 0.0,
            .genderSelected = 0, .memberSelected = 0,
            .listGender = {"Lelaki", "Perempuan"}, .listMembership = {"Yes", "No"}
        },
    };

    DataBillsUI databills = {
        .scrollX = 0, .scrollY = 0, 
        .isPaid = false,
    };
    
    // error pas ada user -> Udah di fix
    // for(int i = 0; i < tempSize; i++){    
    //     userContent.userData[i].id_user = i+1;
    //     userContent.userData[i].gender = LELAKI;
    //     userContent.userData[i].name = "Anama";
    //     userContent.userData[i].nomer_hp = "089512146697";
    // }

    auto userUI = uiUser(&userContent);
    auto bioskopUI = BioskopUI(&dataBioskop);
    auto billsUI = BillsUI(&databills, &userContent, &dataBioskop);

    auto containerMid = Container::Horizontal({
        userUI, bioskopUI, billsUI
    });

    auto comboUI = Renderer(containerMid, [&]{
        auto [w,h] = Terminal::Size();
        return hbox({
            userUI->Render() | size(WIDTH, EQUAL, w / 3),
            bioskopUI->Render() | size(WIDTH, EQUAL, w / 3),
            billsUI->Render() | size(WIDTH, EQUAL, w / 3)
        }) | yflex;
    });

    Box positionButtonExit;
    auto buttonExit = SimpleButton("Exit", false, false, color(Color::Red), &positionButtonExit);
    auto bottomUI = Renderer([&]{
        return hbox({
            hbox({
                emptyElement() | size(WIDTH, EQUAL, 1),
                text("Github: https://github.com/afazta/ticketing") | color(Color::NavajoWhite3),
                separatorEmpty(),
            }),
            filler(),
            buttonExit->Render(),
            emptyElement() | size(WIDTH, EQUAL, 1),
        }) | size(HEIGHT, EQUAL, 1);
    });

    auto finishButtonPaid = SimpleButton("Finish", true, true, color(Color::Blue), &databills.finishPaidPosition);
    finishButtonPaid |= CatchEvent([&](Event e){
        bool hovered = databills.finishPaidPosition.Contain(e.mouse().x, e.mouse().y);
        if(
            hovered &&
            e.is_mouse() &&
            e.mouse().button == Mouse::Left &&
            e.mouse().motion == Mouse::Pressed
        ){
            screen.Exit();
            return true;
        }
        return false;
    });
    auto containerPaid = Container::Vertical({finishButtonPaid});
    containerPaid |= Renderer([&](Element inner){
        return vbox({
           text("Payment Succes") | hcenter | color(Color::Green) | bold,
           separator() | color(Color::GrayDark),
           hbox({
               emptyElement() | size(WIDTH, EQUAL, 1),
            text("Thank you for purchasing cinema tickets at VVIP :)") | center | flex,
               emptyElement() | size(WIDTH, EQUAL, 1),
           }),
           separator() | color(Color::GrayDark),
           inner,
        }) | borderStyled(Color::GrayDark) | center;
    });
    
    auto layout = Container::Vertical({
        comboUI,
        containerPaid
    });
    
    auto components = Renderer(layout, [&]{
        return vbox({
            title->Render(),
            // separator(),
            comboUI->Render(),
            separator() | color(Color::GrayDark),
            bottomUI->Render(),
        }) | borderStyled(ROUNDED, Color::GrayDark);
    });
    components |= Modal(containerPaid, &databills.isPaid);
    components |= CatchEvent([&](Event e){
        bool hovered = positionButtonExit.Contain(e.mouse().x, e.mouse().y);
        if(
            hovered &&
            e.is_mouse() &&
            e.mouse().button == Mouse::Left &&
            e.mouse().motion == Mouse::Pressed
        ){
            screen.Exit();
            return true;
        }
        return false;
    });
    screen.Loop(components);
    userContent.userData.clear();
    userContent.add_user_ui.listGender.clear();
    userContent.add_user_ui.listMembership.clear();
    dataBioskop.data.clear();
    dataBioskop.listPositionElement.clear();
    dataBioskop.selectedFilm.clear();
    
    return 0;
}