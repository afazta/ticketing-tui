#include "bills.hxx"
#include "menu.hxx"
#include "user.hxx"
#include <cstdlib>
#include <ftxui/component/event.hpp>
#include <ftxui/screen/string.hpp>
#include <string>
#include <utils.hxx>
#include <ftxui/component/app.hpp>
#include <ftxui/component/component.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/ftxui.hpp>

using namespace ftxui;

// wrapping label and value by data
Element WrapField(std::string label, std::string value) {
    return Renderer([label,value]{
        return hbox({
            emptyElement() | size(WIDTH, EQUAL, 1),
            hbox({
                text(label) | size(WIDTH, EQUAL, 15), // label
                separator() | color(Color::GrayDark),
            }),
            emptyElement() | size(WIDTH, EQUAL, 1),
            text(value), // value from data
            emptyElement() | size(WIDTH, EQUAL, 1),
        });
    })->Render();
}

// page bills
Component BillsUI(DataBillsUI *databills, UserContent *usercontent, DataCinemaUI *datacinema){
    auto buttonPay = SimpleButton("Pay", true, true, color(Color::Green), &databills->buttonPayPosition);
    buttonPay |= CatchEvent([databills](Event e){
        bool hovered = databills->buttonPayPosition.Contain(e.mouse().x, e.mouse().y);
        if(
            hovered &&
            e.is_mouse() &&
            e.mouse().button == Mouse::Left &&
            e.mouse().motion == Mouse::Pressed
        ){
            databills->isPaid = !databills->isPaid;
            return true;
        }
        return false;
    }); // button for paid the struct
    auto wrapButton = Renderer(buttonPay,[usercontent,datacinema, buttonPay]{
        return vbox({
            separator() | color(Color::GrayDark),
            buttonPay->Render(),
        });
    }) | Maybe([usercontent,datacinema]{ return !usercontent->userData.empty() && !datacinema->selectedFilm.empty();});
    auto container = Container::Vertical({
        wrapButton
    });
    auto render = Renderer(container, [databills, usercontent, datacinema, wrapButton]{
        Element content;
        if (datacinema->selectedFilm.empty() || usercontent->userData.empty()) {
            databills->lastSeatNumber = 0;
            content = center(text("No user added or films selected yet"));
        }else{
            if(databills->lastSeatNumber == 0) databills->lastSeatNumber = rand() % 101;
            int sizeUser = usercontent->userData.size();
            std::string listSeat = "";
            for(int i = 0; i < sizeUser; i++) listSeat += std::to_string(databills->lastSeatNumber + i) + ", ";
            std::string listNameUser = "";
            std::string listTitle = "";
            int totalPrice = 0;
            bool hisMember = false;
            // looping for adding listname and totalPrice
            for (auto sf: datacinema->selectedFilm) {
                listTitle += datacinema->data[sf - 1]["title"].get<std::string>() + ", ";
                totalPrice += datacinema->data[sf - 1]["price"].get<int>();
            }
            // totalPrice di mutiplied by total user who join the group to watch
            totalPrice *= sizeUser;
            for (auto ud: usercontent->userData) {
                listNameUser += ud.name + ", ";
                if(ud.memberSelected == 0) hisMember = true;
            }
            // temporary price for user who have member card
            int tempPrice = 0;
            if(hisMember) tempPrice = totalPrice * 0.25;
            totalPrice -= tempPrice;
            // list elemt bills
            content = vbox({
                WrapField("User Groups", listNameUser),
                separator() | color(Color::GrayDark),
                WrapField("Selected Films", listTitle),
                separator() | color(Color::GrayDark),
                WrapField("Have Member", hisMember ? "Yes" : "No"),
                separator() | color(Color::GrayDark),
                WrapField("Seat Number", listSeat),
                separator() | color(Color::GrayDark),
                WrapField("Total Price", std::to_string(totalPrice)),
                separator() | color(Color::GrayDark),
            }) 
            | vscroll_indicator 
            | hscroll_indicator
            | focusPositionRelative(databills->scrollX, databills->scrollY)
            | frame
            | reflect(databills->billsPosition);
        }
        // layout for bills ui when ready
        return vbox({
           hcenter(text("Bills")),
           separator() | color(Color::GrayDark),
           content | yflex,
           wrapButton->Render(),
        }) ;
    });

    render |= borderStyled(Color::GrayDark);
    // function for scrolling bills ui
    render |= CatchEvent([databills](Event event){
        bool hovered = databills->billsPosition.Contain(event.mouse().x, event.mouse().y);
        float scrollY = databills->scrollY;
        float scrollX = databills->scrollX;
        if(hovered && event.is_mouse()){
            if(event.mouse().button == Mouse::WheelDown) databills->scrollY = std::min(1.0, scrollY + 0.05);
            if(event.mouse().button == Mouse::WheelUp) databills->scrollY = std::max(0.0, scrollY - 0.05);
            if(event.mouse().button == Mouse::WheelLeft) databills->scrollX = std::min(1.0, scrollX + 0.05);
            if(event.mouse().button == Mouse::WheelRight) databills->scrollX = std::max(0.0, scrollX - 0.05);
            return true;
        }
        return false;
    });
    
    return render;
}
