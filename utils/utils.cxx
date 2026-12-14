#include "menu.hxx"
#include <cstddef>
#include <nlohmann/json.hpp>
#include <fstream>
#include <ftxui/component/component.hpp>
#include <ftxui/dom/elements.hpp>
#include <string>
#include <user.hxx>
using namespace ftxui;
using namespace nlohmann;

Component SimpleButton(
    std::string name, 
    bool usingflex,
    bool usingfiller,
    Decorator selfColor,
    Box *box
){
    return Renderer([name, usingflex, usingfiller, selfColor, box]{
        auto bbx = hbox({
            text("["),
            (usingfiller ? filler() : emptyElement() | size(WIDTH, EQUAL, 2)),
            text(name),
            (usingfiller ? filler() : emptyElement() | size(WIDTH, EQUAL, 2)),
            text("]")
        });
        if(usingflex) bbx |= xflex;
        bbx |= selfColor | reflect(*box);
        return bbx;
    });
}

int readingBioskopFile(DataBioskopUI *databioskop){
    std::ifstream f("./bioskop.json");
    if(!f.is_open()) return 0;
    databioskop->data = json::parse(f);
    databioskop->sizeData = databioskop->data.count("title");
    // for(auto it: data){
        // it.get<typename ValueTypeCV>()
        // it["title"].get<std::string>();
    // }
    return 1;
}