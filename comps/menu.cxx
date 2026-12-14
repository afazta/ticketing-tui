#include "menu.hxx"
#include "nlohmann/json_fwd.hpp"
#include <algorithm>
#include <ftxui/component/app.hpp>
#include <ftxui/component/component.hpp>
#include <ftxui/component/component_options.hpp>
#include <ftxui/component/event.hpp>
#include <ftxui/component/mouse.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/dom/node.hpp>
#include <ftxui/ftxui.hpp>
#include <ftxui/screen/box.hpp>
#include <ftxui/screen/color.hpp>
#include <iterator>
#include <string>
using namespace nlohmann;
using namespace ftxui;

void updListBioskop(DataBioskopUI *databioskop) {
    databioskop->listFilmElement.clear();
    databioskop->listPositionElement.clear();
    auto d = databioskop->data;
    if(databioskop->useSort){
        std::sort(d.begin(), d.end(), [](const json& a, const json& b){
            return a["date"].get<std::string>() < b["date"].get<std::string>();
        });
    }
    for(auto it: d) {
        if(!databioskop->search.empty()) {
            std::string title = it["title"].get<std::string>();
            std::string search = databioskop->search;
            std::transform(title.begin(), title.end(), title.begin(), ::tolower);
            std::transform(search.begin(), search.end(), search.begin(), ::tolower);
            if(title.find(databioskop->search) == std::string::npos) continue;
        }
        auto isSelected = std::find(databioskop->selectedFilm.begin(), databioskop->selectedFilm.end(), it["index"].get<int>());
        auto *box = new Box;
        databioskop->listFilmElement.push_back(
            hbox({
                // separator() | color(Color::Yellow),
                emptyElement() | size(WIDTH, EQUAL, 1),
                vbox({
                    text("Title          : " + it["title"].get<std::string>()),
                    text("Release Date   : " + it["date"].get<std::string>()),
                    text("Price          : " + std::to_string(it["price"].get<int>())),
                    text("Start          : " + it["start"].get<std::string>()),
                    text("Select         : " + static_cast<std::string>(isSelected != databioskop->selectedFilm.end() ? "√" : "☓")),
                }),
                emptyElement() | size(WIDTH, EQUAL, 1),
            }) | reflect(*box)
        );
        databioskop->listPositionElement.push_back({
            .index = it["index"].get<int>(),
            .position = box
        });
        databioskop->listFilmElement.push_back(separator() | color(Color::GrayDark));
    }
}

Component BioskopUI(DataBioskopUI *databioskop) {
    InputOption optionInputSearch;
    optionInputSearch.multiline = false;
    optionInputSearch.transform = [](InputState i){
        // i.element |= ;
        if(i.is_placeholder) i.element |= dim;
        i.element |= color(Color::White);
        return i.element;
    };
    auto inputSearch = Input(&databioskop->search, "search.....", optionInputSearch);

    auto container = Container::Vertical({
        inputSearch,
    });

    auto render = Renderer(container, [
            inputSearch, databioskop
        ]{
            updListBioskop(databioskop);
            return vbox({
                hbox({
                    emptyElement() | size(WIDTH, EQUAL, 1),
                    text("// "),
                    separator() | color(Color::GrayDark),
                    inputSearch->Render(),
                    separator() | color(Color::GrayDark),
                    text(" ⥮") | reflect(databioskop->positionSort),
                    emptyElement() | size(WIDTH, EQUAL, 1),
                }),
                separator() | color(Color::GrayDark),
                vbox(databioskop->listFilmElement)
                | yflex
                | focusPositionRelative(databioskop->scrollX, databioskop->scrollY)
                | vscroll_indicator
                | hscroll_indicator
                | frame
                | reflect(databioskop->positionListUI),
            });
    });

    render |= borderStyled(Color::GrayDark);
    
    render |= CatchEvent([databioskop](Event e){
        // sorting button
        bool hovered = databioskop->positionSort.Contain(e.mouse().x, e.mouse().y);
        if(
            hovered &&
            e.is_mouse() &&
            e.mouse().button == Mouse::Left &&
            e.mouse().motion == Mouse::Pressed
        ){
            databioskop->useSort = !databioskop->useSort;
            return true;
        }
        
        // scrolling UI
        hovered = databioskop->positionListUI.Contain(e.mouse().x, e.mouse().y);
        float scrollY = databioskop->scrollY;
        float scrollX = databioskop->scrollX;
        if(hovered && e.is_mouse()){
            if(e.mouse().button == Mouse::WheelDown) databioskop->scrollY = std::min(1.0, scrollY + 0.05);
            if(e.mouse().button == Mouse::WheelUp) databioskop->scrollY = std::max(0.0, scrollY - 0.05);
            if(e.mouse().button == Mouse::WheelLeft) databioskop->scrollX = std::min(1.0, scrollX + 0.05);
            if(e.mouse().button == Mouse::WheelRight) databioskop->scrollX = std::max(0.0, scrollX - 0.05);
            // return true;
        }

        // select film
        for(auto d: databioskop->listPositionElement){
            bool hovered = d.position->Contain(e.mouse().x, e.mouse().y);
            if(
                hovered &&
                e.is_mouse() &&
                e.mouse().button == Mouse::Left &&
                e.mouse().motion == Mouse::Pressed
            ){
                auto found = std::find(databioskop->selectedFilm.begin(), databioskop->selectedFilm.end(), d.index);
                if(found != databioskop->selectedFilm.end()) {
                    auto posIdx = std::distance(databioskop->selectedFilm.begin(), found);
                    databioskop->selectedFilm.erase(databioskop->selectedFilm.begin() + posIdx);
                }
                else{
                    databioskop->selectedFilm.push_back(d.index);
                }
                return true;
            }
        }
        return false;
    });
    
    return render;
}