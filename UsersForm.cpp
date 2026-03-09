#using <System.dll>
#using <System.Windows.Forms.dll>
#using <System.Drawing.dll>

#include "UsersForm.h"
#include "Storage.h"
#include "AppState.h"

#include "Theme.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace System::Collections::Generic;

namespace BikeServiceHeapSort {

UsersForm::UsersForm()
{
    InitializeComponent();
    LoadData();
    FillGrid();
}

void UsersForm::InitializeComponent()
{
    this->Text = L"Велосервіс — Користувачі";
    this->Width = 900;
    this->Height = 600;
    this->StartPosition = FormStartPosition::CenterParent;

    lblTitle = gcnew Label();
    lblTitle->Text = L"Користувачі";
    lblTitle->Font = gcnew Drawing::Font(L"Segoe UI", 18, FontStyle::Bold);
    lblTitle->Left = 20;
    lblTitle->Top = 15;
    lblTitle->AutoSize = true;

    grid = gcnew DataGridView();
    grid->Left = 20;
    grid->Top = 70;
    grid->Width = 840;
    grid->Height = 280;
    grid->AllowUserToAddRows = false;
    grid->ReadOnly = false;
    grid->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
    grid->MultiSelect = false;
    grid->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;

    grid->Columns->Add(L"Username", L"Логін");
    grid->Columns[0]->ReadOnly = true;
    grid->Columns->Add(L"DisplayName", L"Ім'я (відображення)");
    grid->Columns->Add(L"Role", L"Роль");

    grpAdd = gcnew GroupBox();
    grpAdd->Text = L"Додати нового користувача";
    grpAdd->Left = 20;
    grpAdd->Top = 365;
    grpAdd->Width = 840;
    grpAdd->Height = 120;

    lblUsername = gcnew Label(); lblUsername->Text = L"Логін:"; lblUsername->Left = 15; lblUsername->Top = 28; lblUsername->AutoSize = true;
    tbUsername = gcnew TextBox(); tbUsername->Left = 120; tbUsername->Top = 25; tbUsername->Width = 180;

    lblName = gcnew Label(); lblName->Text = L"Ім'я:"; lblName->Left = 320; lblName->Top = 28; lblName->AutoSize = true;
    tbName = gcnew TextBox(); tbName->Left = 380; tbName->Top = 25; tbName->Width = 200;

    lblPass = gcnew Label(); lblPass->Text = L"Пароль:"; lblPass->Left = 600; lblPass->Top = 28; lblPass->AutoSize = true;
    tbPassword = gcnew TextBox(); tbPassword->Left = 670; tbPassword->Top = 25; tbPassword->Width = 150; tbPassword->UseSystemPasswordChar = true;

    lblRole = gcnew Label(); lblRole->Text = L"Роль:"; lblRole->Left = 15; lblRole->Top = 68; lblRole->AutoSize = true;
    cbRole = gcnew ComboBox(); cbRole->Left = 120; cbRole->Top = 65; cbRole->Width = 180;
    cbRole->DropDownStyle = ComboBoxStyle::DropDownList;
    cbRole->Items->Add(L"Клієнт");
    cbRole->Items->Add(L"Адмін");
    cbRole->SelectedIndex = 0;

    btnAdd = gcnew Button();
    btnAdd->Text = L"Додати";
    btnAdd->Left = 320;
    btnAdd->Top = 63;
    btnAdd->Width = 120;
    btnAdd->Click += gcnew EventHandler(this, &UsersForm::OnAdd);

    grpAdd->Controls->Add(lblUsername);
    grpAdd->Controls->Add(tbUsername);
    grpAdd->Controls->Add(lblName);
    grpAdd->Controls->Add(tbName);
    grpAdd->Controls->Add(lblPass);
    grpAdd->Controls->Add(tbPassword);
    grpAdd->Controls->Add(lblRole);
    grpAdd->Controls->Add(cbRole);
    grpAdd->Controls->Add(btnAdd);

    btnDelete = gcnew Button();
    btnDelete->Text = L"Видалити вибраного";
    btnDelete->Left = 20;
    btnDelete->Top = 500;
    btnDelete->Width = 180;
    btnDelete->Click += gcnew EventHandler(this, &UsersForm::OnDelete);

    btnSave = gcnew Button();
    btnSave->Text = L"Зберегти";
    btnSave->Left = 640;
    btnSave->Top = 500;
    btnSave->Width = 110;
    btnSave->Click += gcnew EventHandler(this, &UsersForm::OnSave);

    btnClose = gcnew Button();
    btnClose->Text = L"Закрити";
    btnClose->Left = 755;
    btnClose->Top = 500;
    btnClose->Width = 105;
    btnClose->DialogResult = System::Windows::Forms::DialogResult::Cancel;

    this->Controls->Add(lblTitle);
    this->Controls->Add(grid);
    this->Controls->Add(grpAdd);
    this->Controls->Add(btnDelete);
    this->Controls->Add(btnSave);
    this->Controls->Add(btnClose);

    this->AcceptButton = btnAdd;
    this->CancelButton = btnClose;

    /* THEME_APPLIED */
    Theme::ApplyForm(this, Theme::BgGreen());
    Theme::StyleTitle(lblTitle);
    
    Theme::StylePrimary(btnAdd, Theme::Green());
    Theme::StyleDanger(btnDelete);
    Theme::StyleSecondary(btnClose);

    Theme::StyleGrid(grid, Theme::Teal());

}

void UsersForm::LoadData()
{
    users = Storage::LoadUsers();
    if (users == nullptr) users = gcnew List<User^>();
}

String^ UsersForm::RoleToText(Role r)
{
    return r == Role::Admin ? L"Адмін" : L"Клієнт";
}

Role UsersForm::TextToRole(String^ s)
{
    if (String::IsNullOrEmpty(s)) return Role::Client;
    return s->Trim()->StartsWith(L"Ад") ? Role::Admin : Role::Client;
}

void UsersForm::FillGrid()
{
    grid->Rows->Clear();
    for each (User^ u in users)
    {
        int idx = grid->Rows->Add(u->Username, u->DisplayName, RoleToText(u->UserRole));
        // зберігаємо посилання на User в Tag рядка (зручно при видаленні)
        grid->Rows[idx]->Tag = u;
    }
}

void UsersForm::OnAdd(Object^, EventArgs^)
{
    String^ uname = tbUsername->Text->Trim();
    String^ dname = tbName->Text->Trim();
    String^ pass = tbPassword->Text;
    Role r = (cbRole->SelectedIndex == 1) ? Role::Admin : Role::Client;

    if (String::IsNullOrEmpty(uname) || String::IsNullOrEmpty(pass))
    {
        MessageBox::Show(L"Вкажіть логін та пароль.", L"Помилка", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        return;
    }

    // перевірка унікальності логіна
    for each (User^ u in users)
    {
        if (String::Compare(u->Username, uname, true) == 0)
        {
            MessageBox::Show(L"Такий логін вже існує.", L"Помилка", MessageBoxButtons::OK, MessageBoxIcon::Warning);
            return;
        }
    }

    if (String::IsNullOrEmpty(dname)) dname = uname;

    User^ nu = gcnew User(uname, dname, pass, r);
    users->Add(nu);

    tbUsername->Text = L"";
    tbName->Text = L"";
    tbPassword->Text = L"";
    cbRole->SelectedIndex = 0;

    FillGrid();
}

void UsersForm::OnDelete(Object^, EventArgs^)
{
    if (grid->SelectedRows->Count == 0) return;
    DataGridViewRow^ row = grid->SelectedRows[0];
    User^ u = dynamic_cast<User^>(row->Tag);
    if (u == nullptr) return;

    // не дозволяємо видалити себе (якщо логін збігається)
    if (AppState::CurrentUser != nullptr && String::Compare(AppState::CurrentUser->Username, u->Username, true) == 0)
    {
        MessageBox::Show(L"Не можна видалити поточного користувача.", L"Заборонено", MessageBoxButtons::OK, MessageBoxIcon::Information);
        return;
    }

    // залишаємо хоча б одного адміна
    if (u->UserRole == Role::Admin)
    {
        int admins = 0;
        for each (User^ x in users) if (x->UserRole == Role::Admin) admins++;
        if (admins <= 1)
        {
            MessageBox::Show(L"Потрібно залишити хоча б одного адміністратора.", L"Заборонено", MessageBoxButtons::OK, MessageBoxIcon::Information);
            return;
        }
    }

    if (MessageBox::Show(L"Видалити користувача '" + u->Username + L"'?", L"Підтвердження",
        MessageBoxButtons::YesNo, MessageBoxIcon::Question) == System::Windows::Forms::DialogResult::Yes)
    {
        users->Remove(u);
        FillGrid();
    }
}

void UsersForm::OnSave(Object^, EventArgs^)
{
    // синхронізуємо можливі зміни DisplayName/Role з таблиці
    for each (DataGridViewRow ^ row in grid->Rows)
    {
        User^ u = dynamic_cast<User^>(row->Tag);
        if (u == nullptr) continue;

        u->DisplayName = Convert::ToString(row->Cells[1]->Value);
        u->UserRole = TextToRole(Convert::ToString(row->Cells[2]->Value));
    }

    Storage::SaveUsers(users);
    MessageBox::Show(L"Користувачі збережені.", L"OK", MessageBoxButtons::OK, MessageBoxIcon::Information);
}

}
