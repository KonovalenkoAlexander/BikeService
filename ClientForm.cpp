#using <System.dll>
#using <System.Windows.Forms.dll>
#using <System.Drawing.dll>

#include "ClientForm.h"
#include "Storage.h"
#include "AppState.h"
#include "NewOrderForm.h"

#include "Theme.h"

using namespace System;
using namespace System::Windows::Forms;

namespace BikeServiceHeapSort {

ClientForm::ClientForm()
{
    InitializeComponent();
    LoadData();
    FillGrid();
}

void ClientForm::InitializeComponent()
{
    this->Text = L"Велосервіс - Клієнт";
    this->Width = 980;
    this->Height = 620;
    this->StartPosition = FormStartPosition::CenterScreen;

    lblTitle = gcnew Label();
    lblTitle->Text = L"Кабінет клієнта";
    lblTitle->Font = gcnew System::Drawing::Font("Segoe UI", 16, System::Drawing::FontStyle::Bold);
    lblTitle->AutoSize = true;
    lblTitle->Left = 20;
    lblTitle->Top = 5;

    lblUser = gcnew Label();
    lblUser->AutoSize = true;
    lblUser->Left = 20;
    lblUser->Top = 55;

    btnNewOrder = gcnew Button();
    btnNewOrder->Text = L"Створити замовлення";
    btnNewOrder->Left = 20;
    btnNewOrder->Top = 85;
    btnNewOrder->Width = 200;
    btnNewOrder->Click += gcnew EventHandler(this, &ClientForm::OnNewOrder);

    btnRefresh = gcnew Button();
    btnRefresh->Text = L"Оновити";
    btnRefresh->Left = 235;
    btnRefresh->Top = 85;
    btnRefresh->Width = 120;
    btnRefresh->Click += gcnew EventHandler(this, &ClientForm::OnRefresh);

    btnLogout = gcnew Button();
    btnLogout->Text = L"Вийти";
    btnLogout->Left = 370;
    btnLogout->Top = 85;
    btnLogout->Width = 120;
    btnLogout->Click += gcnew EventHandler(this, &ClientForm::OnLogout);

    grid = gcnew DataGridView();
    grid->Left = 20;
    grid->Top = 130;
    grid->Width = 920;
    grid->Height = 430;
    grid->ReadOnly = true;
    grid->AllowUserToAddRows = false;
    grid->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
    grid->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;

    grid->Columns->Add("Id", "ID");
    grid->Columns->Add("Bike", L"Велосипед");
    grid->Columns->Add("Brand", L"Бренд");
    grid->Columns->Add("Intake", L"Прийнято");
    grid->Columns->Add("Due", L"Повернути до");
    grid->Columns->Add("Status", L"Статус");
    grid->Columns->Add("Damages", L"Пошкодження/послуги");
    grid->Columns->Add("Price", L"Ціна (грн)");

    // Help long headers fit better.
    try {
        grid->Columns["Id"]->FillWeight = 35;
        grid->Columns["Bike"]->FillWeight = 110;
        grid->Columns["Brand"]->FillWeight = 90;
        grid->Columns["Intake"]->FillWeight = 80;
        grid->Columns["Due"]->FillWeight = 85;
        grid->Columns["Status"]->FillWeight = 80;
        grid->Columns["Damages"]->FillWeight = 150;
        grid->Columns["Price"]->FillWeight = 70;
    }
    catch (...) {}

    this->Controls->Add(lblTitle);
    this->Controls->Add(lblUser);
    this->Controls->Add(btnNewOrder);
    this->Controls->Add(btnRefresh);
    this->Controls->Add(btnLogout);
    this->Controls->Add(grid);

    /* THEME_APPLIED */
    Theme::ApplyForm(this, Theme::BgBlue());
    Theme::StyleTitle(lblTitle);
    Theme::StyleHint(lblUser);

    Theme::StylePrimary(btnNewOrder, Theme::Green());
    Theme::StylePrimary(btnRefresh, Theme::Blue());
    Theme::StyleDanger(btnLogout);

    Theme::StyleGrid(grid, Theme::Blue());

}

void ClientForm::LoadData()
{
    heap = Storage::LoadOrdersHeap();
    if (AppState::CurrentUser != nullptr)
        lblUser->Text = L"Користувач: " + AppState::CurrentUser->DisplayName;
}

void ClientForm::FillGrid()
{
    grid->Rows->Clear();
    if (AppState::CurrentUser == nullptr) return;

    for each (Order^ o in heap->ToList())
    {
        if (o->ClientUsername != AppState::CurrentUser->Username) continue;

        String^ statusText = "";
        switch (o->Status)
        {
        case OrderStatus::Accepted: statusText = L"Прийнято"; break;
        case OrderStatus::InProgress: statusText = L"В роботі"; break;
        case OrderStatus::Ready: statusText = L"Готово"; break;
        case OrderStatus::Returned: statusText = L"Видано"; break;
        default: statusText = "—"; break;
        }

        grid->Rows->Add(
            o->Id.ToString(),
            o->BikeName,
            o->Brand,
            o->IntakeDate.ToString("dd.MM.yyyy"),
            o->DueDate.ToString("dd.MM.yyyy"),
            statusText,
            o->DamagesToText(),
            o->FinalPrice.ToString("0.00")
        );
    }
}

void ClientForm::OnNewOrder(Object^, EventArgs^)
{
    NewOrderForm^ f = gcnew NewOrderForm();
    f->FormClosed += gcnew FormClosedEventHandler(this, &ClientForm::OnChildClosed);
    f->ShowDialog(this);
}

void ClientForm::OnChildClosed(Object^, FormClosedEventArgs^)
{
    LoadData();
    FillGrid();
}

void ClientForm::OnRefresh(Object^, EventArgs^)
{
    LoadData();
    FillGrid();
}

void ClientForm::OnLogout(Object^, EventArgs^)
{
    this->Close();
}

}
