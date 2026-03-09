#using <System.dll>
#using <System.Windows.Forms.dll>
#using <System.Drawing.dll>

#include "NewOrderForm.h"
#include "Storage.h"
#include "AppState.h"
#include "BinaryHeap.h"
#include "Models.h"

#include "Theme.h"

using namespace System;
using namespace System::Windows::Forms;

namespace BikeServiceHeapSort {

NewOrderForm::NewOrderForm()
{
    InitializeComponent();
    UpdateAutoPrice();
}

void NewOrderForm::InitializeComponent()
{
    this->Text = L"Нове замовлення";
    this->Width = 720;
    this->Height = 560;
    this->StartPosition = FormStartPosition::CenterParent;
    this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
    this->MaximizeBox = false;

    lblTitle = gcnew Label();
    lblTitle->Text = L"Створення замовлення (клієнт)";
    lblTitle->Font = gcnew System::Drawing::Font("Segoe UI", 14, System::Drawing::FontStyle::Bold);
    lblTitle->AutoSize = true;
    lblTitle->Left = 20;
    lblTitle->Top = 15;

    lblPhone = gcnew Label(); lblPhone->Text = L"Телефон:"; lblPhone->Left = 20; lblPhone->Top = 65; lblPhone->AutoSize = true;
    tbPhone = gcnew TextBox(); tbPhone->Left = 160; tbPhone->Top = 60; tbPhone->Width = 520;

    lblBike = gcnew Label(); lblBike->Text = L"Назва велосипеда:"; lblBike->Left = 20; lblBike->Top = 105; lblBike->AutoSize = true;
    tbBike = gcnew TextBox(); tbBike->Left = 160; tbBike->Top = 100; tbBike->Width = 520;

    lblBrand = gcnew Label(); lblBrand->Text = L"Бренд:"; lblBrand->Left = 20; lblBrand->Top = 145; lblBrand->AutoSize = true;

    // Випадаючий список брендів.
    // Останній пункт "Інше..." переводить ComboBox у режим введення, щоб клієнт
    // міг вписати свій бренд вручну.
    cbBrand = gcnew ComboBox();
    cbBrand->Left = 160; cbBrand->Top = 140; cbBrand->Width = 520;
    cbBrand->DropDownStyle = ComboBoxStyle::DropDownList;
    cbBrand->Items->AddRange(gcnew array<Object^>{
        L"Trek", L"Specialized", L"Giant", L"Scott", L"Cannondale",
        L"Merida", L"Cube", L"GT", L"Orbea", L"Polygon",
        L"Decathlon", L"Інше..."
    });
    cbBrand->SelectedIndex = 0;
    cbBrand->SelectedIndexChanged += gcnew EventHandler(this, &NewOrderForm::OnBrandChanged);

    lblDue = gcnew Label(); lblDue->Text = L"Повернути до:"; lblDue->Left = 20; lblDue->Top = 185; lblDue->AutoSize = true;
    dpDue = gcnew DateTimePicker(); dpDue->Left = 160; dpDue->Top = 180; dpDue->Width = 200;
    dpDue->Format = DateTimePickerFormat::Short;
    dpDue->Value = DateTime::Now.AddDays(3);

    lblDamages = gcnew Label(); lblDamages->Text = L"Пошкодження/\r\nпослуги:";
    lblDamages->Left = 20; lblDamages->Top = 225; lblDamages->AutoSize = true;
    clbDamages = gcnew CheckedListBox();
    clbDamages->Left = 160; clbDamages->Top = 220; clbDamages->Width = 520; clbDamages->Height = 130;
    clbDamages->CheckOnClick = true;
    clbDamages->Items->Add(L"Прокол/камера (150 грн)");
    clbDamages->Items->Add(L"Налаштування гальм (200 грн)");
    clbDamages->Items->Add(L"Заміна ланцюга (350 грн)");
    clbDamages->Items->Add(L"Налаштування передач (250 грн)");
    clbDamages->Items->Add(L"Правка колеса (300 грн)");
    clbDamages->Items->Add(L"Повне ТО (800 грн)");
    clbDamages->ItemCheck += gcnew ItemCheckEventHandler(this, &NewOrderForm::OnDamagesItemCheck);

    lblDesc = gcnew Label(); lblDesc->Text = L"Опис/деталі:"; lblDesc->Left = 20; lblDesc->Top = 370; lblDesc->AutoSize = true;
    tbDesc = gcnew TextBox();
    tbDesc->Left = 160; tbDesc->Top = 365; tbDesc->Width = 520; tbDesc->Height = 70;
    tbDesc->Multiline = true;

    lblAutoPrice = gcnew Label(); lblAutoPrice->Text = L"Авто-ціна:"; lblAutoPrice->Left = 20; lblAutoPrice->Top = 450; lblAutoPrice->AutoSize = true;
    lblAutoPriceValue = gcnew Label(); lblAutoPriceValue->Left = 160; lblAutoPriceValue->Top = 450; lblAutoPriceValue->AutoSize = true;
    lblAutoPriceValue->Font = gcnew System::Drawing::Font("Segoe UI", 10, System::Drawing::FontStyle::Bold);

    btnCreate = gcnew Button();
    btnCreate->Text = L"Створити";
    btnCreate->Left = 470;
    btnCreate->Top = 480;
    btnCreate->Width = 110;
    btnCreate->Click += gcnew EventHandler(this, &NewOrderForm::OnCreate);

    btnCancel = gcnew Button();
    btnCancel->Text = L"Скасувати";
    btnCancel->Left = 580;
    btnCancel->Top = 480;
    btnCancel->Width = 110;
    btnCancel->Click += gcnew EventHandler(this, &NewOrderForm::OnCancel);

    this->Controls->Add(lblTitle);
    this->Controls->Add(lblPhone);
    this->Controls->Add(tbPhone);
    this->Controls->Add(lblBike);
    this->Controls->Add(tbBike);
    this->Controls->Add(lblBrand);
    this->Controls->Add(cbBrand);
    this->Controls->Add(lblDue);
    this->Controls->Add(dpDue);
    this->Controls->Add(lblDamages);
    this->Controls->Add(clbDamages);
    this->Controls->Add(lblDesc);
    this->Controls->Add(tbDesc);
    this->Controls->Add(lblAutoPrice);
    this->Controls->Add(lblAutoPriceValue);
    this->Controls->Add(btnCreate);
    this->Controls->Add(btnCancel);

    /* THEME_APPLIED */
    Theme::ApplyForm(this, Theme::BgOrange());
    Theme::StyleTitle(lblTitle);

    Theme::StyleInput(tbBike);
    Theme::StyleInput(cbBrand);
    Theme::StyleInput(tbPhone);
    Theme::StyleInput(dpDue);
    Theme::StyleInput(tbDesc);
    Theme::StyleInput(clbDamages);

    Theme::StylePrimary(btnCreate, Theme::Green());
    Theme::StyleSecondary(btnCancel);

}

void NewOrderForm::UpdateAutoPrice()
{
    DamageFlags df = DamageFlags::None;
    for (int i = 0; i < clbDamages->Items->Count; i++)
    {
        if (!clbDamages->GetItemChecked(i)) continue;
        switch (i)
        {
        case 0: df = (DamageFlags)((int)df | (int)DamageFlags::FlatTire); break;
        case 1: df = (DamageFlags)((int)df | (int)DamageFlags::BrakeAdjust); break;
        case 2: df = (DamageFlags)((int)df | (int)DamageFlags::ChainReplace); break;
        case 3: df = (DamageFlags)((int)df | (int)DamageFlags::GearTune); break;
        case 4: df = (DamageFlags)((int)df | (int)DamageFlags::WheelTrue); break;
        case 5: df = (DamageFlags)((int)df | (int)DamageFlags::FullService); break;
        default: break;
        }
    }
    double price = Storage::CalcAutoPrice(df);
    lblAutoPriceValue->Text = price.ToString("0.00") + L" грн";
}

void NewOrderForm::OnDamagesItemCheck(Object^, ItemCheckEventArgs^)
{
    // ItemCheck викликається ДО оновлення прапорця — оновимо після нього
    this->BeginInvoke(gcnew MethodInvoker(this, &NewOrderForm::UpdateAutoPrice));
}

void NewOrderForm::OnBrandChanged(Object^, EventArgs^)
{
    // Якщо користувач обрав останній пункт "Інше..." — дозволяємо вводити текст.
    // У режимі DropDown можна вписати свій бренд і при потребі все одно розкрити список.
    if (cbBrand->SelectedItem != nullptr && cbBrand->SelectedItem->ToString() == L"Інше...")
    {
        cbBrand->DropDownStyle = ComboBoxStyle::DropDown;
        cbBrand->Text = L"";   // очищаємо, щоб відразу вводити
        cbBrand->Focus();
    }
    else
    {
        // Повертаємо режим лише вибору зі списку для стандартних брендів.
        cbBrand->DropDownStyle = ComboBoxStyle::DropDownList;
    }
}

void NewOrderForm::OnCancel(Object^, EventArgs^)
{
    this->Close();
}

void NewOrderForm::OnCreate(Object^, EventArgs^)
{
    if (AppState::CurrentUser == nullptr)
    {
        MessageBox::Show(L"Немає активного користувача.", L"Помилка", MessageBoxButtons::OK, MessageBoxIcon::Error);
        return;
    }

    if (String::IsNullOrWhiteSpace(tbPhone->Text) ||
        String::IsNullOrWhiteSpace(tbBike->Text) ||
        String::IsNullOrWhiteSpace(cbBrand->Text))
    {
        MessageBox::Show(L"Заповніть телефон, назву велосипеда і бренд.", L"Помилка", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        return;
    }

    DamageFlags df = DamageFlags::None;
    for (int i = 0; i < clbDamages->Items->Count; i++)
    {
        if (!clbDamages->GetItemChecked(i)) continue;
        switch (i)
        {
        case 0: df = (DamageFlags)((int)df | (int)DamageFlags::FlatTire); break;
        case 1: df = (DamageFlags)((int)df | (int)DamageFlags::BrakeAdjust); break;
        case 2: df = (DamageFlags)((int)df | (int)DamageFlags::ChainReplace); break;
        case 3: df = (DamageFlags)((int)df | (int)DamageFlags::GearTune); break;
        case 4: df = (DamageFlags)((int)df | (int)DamageFlags::WheelTrue); break;
        case 5: df = (DamageFlags)((int)df | (int)DamageFlags::FullService); break;
        default: break;
        }
    }

    BinaryHeap^ heap = Storage::LoadOrdersHeap();

    Order^ o = gcnew Order();
    o->Id = Storage::NextOrderId(heap);
    o->ClientUsername = AppState::CurrentUser->Username;
    o->ClientName = AppState::CurrentUser->DisplayName;
    o->Phone = tbPhone->Text->Trim();
    o->BikeName = tbBike->Text->Trim();
    o->Brand = cbBrand->Text->Trim();
    o->IntakeDate = DateTime::Now;
    o->DueDate = dpDue->Value.Date;
    o->Status = OrderStatus::Accepted;
    o->Damages = df;
    o->Description = (tbDesc->Text == nullptr ? "" : tbDesc->Text);
    o->AutoPrice = Storage::CalcAutoPrice(df);
    o->FinalPrice = o->AutoPrice;
    o->PriceManuallyEdited = false;

    heap->Insert(o);
    Storage::SaveOrdersHeap(heap);

    MessageBox::Show(L"Замовлення створено. ID = " + o->Id, L"Готово",
        MessageBoxButtons::OK, MessageBoxIcon::Information);

    this->Close();
}

}
