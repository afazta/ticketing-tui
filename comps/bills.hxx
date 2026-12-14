#pragma  once
#include "menu.hxx"
#include "user.hxx"
#include <ftxui/component/app.hpp>
#include <ftxui/screen/box.hpp>

typedef struct {
    float scrollX;
    float scrollY;
    int lastSeatNumber;
    bool isPaid;
    ftxui::Box finishPaidPosition;
    ftxui::Box billsPosition;
    ftxui::Box buttonPayPosition;
}DataBillsUI;

ftxui::Component BillsUI(DataBillsUI *databills, UserContent *usercontent, DataBioskopUI *databioskop);