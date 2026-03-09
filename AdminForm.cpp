#using <System.dll>
#using <System.Windows.Forms.dll>
#using <System.Drawing.dll>

#include "AdminForm.h"
#include "Storage.h"
#include "AppState.h"
#include "SortCompareForm.h"
#include "UsersForm.h"
#include "Sorting.h"

#include "Theme.h"

using namespace System;
using namespace System::Windows::Forms;

namespace BikeServiceHeapSort {

AdminForm::AdminForm()
{
    InitializeComponent();

    // Keep right-side controls inside the visible client area
    this->Resize += gcnew EventHandler(this, &AdminForm::OnLayoutFix);
    this->Shown  += gcnew EventHandler(this, &AdminForm::OnLayoutFix);

    LoadData();
    FillGrid();
}

void AdminForm::OnLayoutFix(Object^ sender, EventArgs^ e)
{
    // Layout tuned for 100% DPI: avoid overlaps and keep long text readable.
    const int rightMargin = 30;
    const int spacing = 10;

    // Row Y positions
    const int editRowY = 125;   // price/status/apply
    const int sortRowY = 165;   // sorting controls
    const int gridTopY = 210;   // table

    // Put "Користувачі" on the same row as the main buttons (not in the title area).
    if (btnUsers != nullptr && btnRefresh != nullptr)
        btnUsers->Top = btnRefresh->Top;

    // Move edit controls to a dedicated row (so the label doesn't hide behind buttons).
    if (lblEdit != nullptr) lblEdit->Top = editRowY + 6;
    if (nudFinalPrice != nullptr) nudFinalPrice->Top = editRowY;
    if (cbStatus != nullptr) cbStatus->Top = editRowY;
    if (btnApplyToSelected != nullptr) btnApplyToSelected->Top = editRowY;

    // Move sorting controls below the edit row.
    if (lblSort != nullptr) lblSort->Top = sortRowY + 6;
    if (cbSortAlgo != nullptr) cbSortAlgo->Top = sortRowY;
    if (cbSortBy != nullptr) cbSortBy->Top = sortRowY;
    if (btnSortApply != nullptr) btnSortApply->Top = sortRowY;

    // Grid below both rows.
    if (grid != nullptr)
    {
        grid->Top = gridTopY;
        grid->Left = 20;
        grid->Width = this->ClientSize.Width - 40;
        grid->Height = this->ClientSize.Height - gridTopY - 20;
    }

    int right = this->ClientSize.Width - rightMargin;

    // Right aligned top-row button.
    if (btnUsers != nullptr)
        btnUsers->Left = right - btnUsers->Width;

    // Right aligned edit block (Apply, Status, Price) + label takes the remaining width.
    if (btnApplyToSelected != nullptr && cbStatus != nullptr && nudFinalPrice != nullptr)
    {
        btnApplyToSelected->Left = right - btnApplyToSelected->Width;

        cbStatus->Left = btnApplyToSelected->Left - spacing - cbStatus->Width;
        nudFinalPrice->Left = cbStatus->Left - spacing - nudFinalPrice->Width;

        if (lblEdit != nullptr)
        {
            lblEdit->Left = 20;
            int maxW = nudFinalPrice->Left - spacing - lblEdit->Left;
            if (maxW < 80) maxW = 80;
            lblEdit->Width = maxW;
        }
    }
}

String^ AdminForm::StatusToText(OrderStatus s)
{
    switch (s)
    {
    case OrderStatus::Accepted: return L"Прийнято";
    case OrderStatus::InProgress: return L"В роботі";
    case OrderStatus::Ready: return L"Готово";
    case OrderStatus::Returned: return L"Видано";
    default: return "—";
    }
}

OrderStatus AdminForm::TextToStatus(String^ s)
{
    if (s == L"Прийнято") return OrderStatus::Accepted;
    if (s == L"В роботі") return OrderStatus::InProgress;
    if (s == L"Готово") return OrderStatus::Ready;
    if (s == L"Видано") return OrderStatus::Returned;
    return OrderStatus::Accepted;
}


int AdminForm::CompareOrders(Order^ a, Order^ b)
{
    if (a->DueDate < b->DueDate) return -1;
    if (a->DueDate > b->DueDate) return 1;
    if (a->Id < b->Id) return -1;
    if (a->Id > b->Id) return 1;
    return 0;
}
void AdminForm::InitializeComponent()
{
    this->Text = L"Велосервіс - Адмін";
    this->Width = 1180;
    this->Height = 680;
    this->StartPosition = FormStartPosition::CenterScreen;

    lblTitle = gcnew Label();
    lblTitle->Text = L"Адмін-панель";
    lblTitle->Font = gcnew System::Drawing::Font("Segoe UI", 16, System::Drawing::FontStyle::Bold);
    lblTitle->AutoSize = true;
    lblTitle->Left = 20;
    lblTitle->Top = 5;

    lblUser = gcnew Label();
    lblUser->AutoSize = true;
    lblUser->Left = 20;
    lblUser->Top = 55;

    btnRefresh = gcnew Button();
    btnRefresh->Text = L"Оновити";
    btnRefresh->Left = 20;
    btnRefresh->Top = 85;
    btnRefresh->Width = 120;
    btnRefresh->Click += gcnew EventHandler(this, &AdminForm::OnRefresh);

    btnSave = gcnew Button();
    btnSave->Text = L"Зберегти зміни";
    btnSave->Left = 150;
    btnSave->Top = 85;
    btnSave->Width = 150;
    btnSave->Click += gcnew EventHandler(this, &AdminForm::OnSave);

    btnSortCompare = gcnew Button();
    btnSortCompare->Text = L"Порівняння сортувань";
    btnSortCompare->Left = 310;
    btnSortCompare->Top = 85;
    btnSortCompare->Width = 200;
    btnSortCompare->Click += gcnew EventHandler(this, &AdminForm::OnSortCompare);





btnUsers = gcnew Button();
btnUsers->Text = L"Користувачі";
// Place the Users button on the top-right so it doesn't overlap the edit section.
// Keep a consistent right margin (was too far from the right edge).
btnUsers->Left = 1080;
btnUsers->Top = 85;
btnUsers->Anchor = AnchorStyles::Top | AnchorStyles::Right;
btnUsers->Width = 140;
btnUsers->Click += gcnew EventHandler(this, &AdminForm::OnUsers);
// Сортування таблиці (вибір алгоритму)
lblSort = gcnew Label();
lblSort->Text = L"Сортування:";
lblSort->Left = 20;
lblSort->Top = 171;
lblSort->AutoSize = true;

cbSortAlgo = gcnew ComboBox();
cbSortAlgo->Left = 110;
cbSortAlgo->Top = 165;
cbSortAlgo->Width = 190;
cbSortAlgo->DropDownStyle = ComboBoxStyle::DropDownList;
cbSortAlgo->Items->Add(L"HeapSort (базовий)");
cbSortAlgo->Items->Add(L"QuickSort");
cbSortAlgo->Items->Add(L"MergeSort");
cbSortAlgo->Items->Add(L"InsertionSort");
cbSortAlgo->Items->Add(L"BubbleSort");
cbSortAlgo->SelectedIndex = 0;

cbSortBy = gcnew ComboBox();
cbSortBy->Left = 310;
cbSortBy->Top = 165;
cbSortBy->Width = 170;
cbSortBy->DropDownStyle = ComboBoxStyle::DropDownList;
cbSortBy->Items->Add(L"Повернути (дата)");
cbSortBy->Items->Add(L"Фінальна ціна");
cbSortBy->Items->Add(L"ID");
cbSortBy->SelectedIndex = 0;

btnSortApply = gcnew Button();
btnSortApply->Text = L"Сортувати";
btnSortApply->Left = 490;
btnSortApply->Top = 165;
btnSortApply->Width = 120;
btnSortApply->Click += gcnew EventHandler(this, &AdminForm::OnSortApply);
    lblEdit = gcnew Label();
    lblEdit->Text = L"Редагування вибраного замовлення:";
    // We control size/position in OnLayoutFix; ellipsis prevents clipping when space is tight.
    lblEdit->Left = 20;
    lblEdit->Top = 131;
    lblEdit->AutoSize = false;
    lblEdit->AutoEllipsis = true;
    lblEdit->Height = 24;
    lblEdit->Width = 600;
    lblEdit->TextAlign = System::Drawing::ContentAlignment::MiddleLeft;

    nudFinalPrice = gcnew NumericUpDown();
    nudFinalPrice->Left = 820;
    nudFinalPrice->Top = 125;
    nudFinalPrice->Width = 110;
    nudFinalPrice->Minimum = 0;
    nudFinalPrice->Maximum = 100000;
    nudFinalPrice->DecimalPlaces = 2;
    nudFinalPrice->Increment = 50;

    cbStatus = gcnew ComboBox();
    cbStatus->Left = 940;
    cbStatus->Top = 125;
    cbStatus->Width = 120;
    cbStatus->DropDownStyle = ComboBoxStyle::DropDownList;
    cbStatus->Items->Add(L"Прийнято");
    cbStatus->Items->Add(L"В роботі");
    cbStatus->Items->Add(L"Готово");
    cbStatus->Items->Add(L"Видано");
    cbStatus->SelectedIndex = 0;

    btnApplyToSelected = gcnew Button();
    btnApplyToSelected->Text = L"Застосувати";
// Make the "Apply" button wide enough for the full Ukrainian text and keep right margin.
btnApplyToSelected->Left = 1070;
btnApplyToSelected->Top = 125;
btnApplyToSelected->Width = 150;
    btnApplyToSelected->Click += gcnew EventHandler(this, &AdminForm::OnApply);

    grid = gcnew DataGridView();
    grid->Left = 20;
    grid->Top = 210;
    grid->Width = 1120;
    grid->Height = 450;
    grid->AllowUserToAddRows = false;
    grid->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
    grid->MultiSelect = false;
    grid->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;

    grid->Columns->Add("Id", "ID");
    grid->Columns->Add("Client", L"Клієнт");
    grid->Columns->Add("Phone", L"Телефон");
    grid->Columns->Add("Bike", L"Велосипед");
    grid->Columns->Add("Brand", L"Бренд");
    grid->Columns->Add("Intake", L"Здали в сервіс");
    grid->Columns->Add("Due", L"Повернути");
    grid->Columns->Add("Status", L"Статус");
    grid->Columns->Add("Damages", L"Пошкодження/послуги");
    grid->Columns->Add("AutoPrice", L"Авто-ціна");
    grid->Columns->Add("FinalPrice", L"Фінальна ціна");

    // Improve readability (avoid header clipping on long captions).
    try {
        grid->Columns["Id"]->FillWeight = 35;
        grid->Columns["Client"]->FillWeight = 120;
        grid->Columns["Phone"]->FillWeight = 90;
        grid->Columns["Bike"]->FillWeight = 90;
        grid->Columns["Brand"]->FillWeight = 80;
        grid->Columns["Intake"]->FillWeight = 75;
        grid->Columns["Due"]->FillWeight = 75;
        grid->Columns["Status"]->FillWeight = 70;
        grid->Columns["Damages"]->FillWeight = 150;
        grid->Columns["AutoPrice"]->FillWeight = 65;
        grid->Columns["FinalPrice"]->FillWeight = 70;
    }
    catch (...) {}

    grid->ReadOnly = true;
    grid->SelectionChanged += gcnew EventHandler(this, &AdminForm::OnGridSelectionChanged);

    this->Controls->Add(lblTitle);
    this->Controls->Add(lblUser);
    this->Controls->Add(btnRefresh);
    this->Controls->Add(btnSave);
    this->Controls->Add(btnSortCompare);
    this->Controls->Add(btnUsers);
    this->Controls->Add(lblSort);
    this->Controls->Add(cbSortAlgo);
    this->Controls->Add(cbSortBy);
    this->Controls->Add(btnSortApply);
    this->Controls->Add(lblEdit);
    this->Controls->Add(nudFinalPrice);
    this->Controls->Add(cbStatus);
    this->Controls->Add(btnApplyToSelected);
    this->Controls->Add(grid);

    /* THEME_APPLIED */
    Theme::ApplyForm(this, Theme::BgGreen());
    Theme::StyleTitle(lblTitle);
    Theme::StyleHint(lblUser);

    Theme::StylePrimary(btnRefresh, Theme::Blue());
    Theme::StylePrimary(btnSave, Theme::Green());
    Theme::StylePrimary(btnSortCompare, Theme::Purple());
    Theme::StylePrimary(btnUsers, Theme::Teal());
    Theme::StylePrimary(btnApplyToSelected, Theme::Orange());
    Theme::StylePrimary(btnSortApply, Theme::Blue());

    Theme::StyleInput(cbSortAlgo);
    Theme::StyleInput(cbSortBy);
    Theme::StyleInput(cbStatus);

    Theme::StyleGrid(grid, Theme::Blue());

}

void AdminForm::LoadData()
{
    heap = Storage::LoadOrdersHeap();
    viewOrders = heap->ToList();
if (AppState::CurrentUser != nullptr)
        lblUser->Text = L"Користувач: " + AppState::CurrentUser->DisplayName;
}

void AdminForm::FillGrid()
{
    grid->Rows->Clear();

    // Для відображення відсортуємо список за датою повернення (простий Selection sort не потрібен тут),
    // але heap виступає базовою структурою збереження.
    List<Order^>^ list = (viewOrders != nullptr) ? viewOrders : heap->ToList();
    for each (Order^ o in list)
    {
        grid->Rows->Add(
            o->Id.ToString(),
            o->ClientName,
            o->Phone,
            o->BikeName,
            o->Brand,
            o->IntakeDate.ToString("dd.MM.yyyy"),
            o->DueDate.ToString("dd.MM.yyyy"),
            StatusToText(o->Status),
            o->DamagesToText(),
            o->AutoPrice.ToString("0.00"),
            o->FinalPrice.ToString("0.00")
        );
    }

    if (grid->Rows->Count > 0)
        grid->Rows[0]->Selected = true;
    OnGridSelectionChanged(nullptr, nullptr);
}

void AdminForm::OnRefresh(Object^, EventArgs^)
{
    LoadData();
    FillGrid();
}

void AdminForm::OnSave(Object^, EventArgs^)
{
    Storage::SaveOrdersHeap(heap);
    MessageBox::Show(L"Збережено у бінарний файл orders.bin", L"Готово", MessageBoxButtons::OK, MessageBoxIcon::Information);
}

void AdminForm::OnGridSelectionChanged(Object^, EventArgs^)
{
    if (grid->SelectedRows->Count == 0) return;
    DataGridViewRow^ row = grid->SelectedRows[0];
    int id = Int32::Parse((String^)row->Cells["Id"]->Value);
    Order^ o = heap->FindById(id);
    if (o == nullptr) return;

    nudFinalPrice->Value = (Decimal)o->FinalPrice;
    cbStatus->SelectedItem = StatusToText(o->Status);
}

void AdminForm::OnApply(Object^, EventArgs^)
{
    if (grid->SelectedRows->Count == 0)
    {
        MessageBox::Show(L"Оберіть замовлення у таблиці.", L"Увага", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        return;
    }
    DataGridViewRow^ row = grid->SelectedRows[0];
    int id = Int32::Parse((String^)row->Cells["Id"]->Value);
    Order^ o = heap->FindById(id);
    if (o == nullptr) return;

    o->FinalPrice = (double)nudFinalPrice->Value;
    o->PriceManuallyEdited = true;
    o->Status = TextToStatus((String^)cbStatus->SelectedItem);

    // оновимо рядок у гріді
    row->Cells["FinalPrice"]->Value = o->FinalPrice.ToString("0.00");
    row->Cells["Status"]->Value = StatusToText(o->Status);
}





void AdminForm::OnUsers(Object^ sender, EventArgs^ e)
{
    UsersForm^ uf = gcnew UsersForm();
    uf->ShowDialog(this);
}
void AdminForm::OnSortApply(Object^ sender, EventArgs^ e)
{
    if (heap == nullptr) return;

    array<Order^>^ arr = heap->ToList()->ToArray();

    OrderSortKey key = OrderSortKey::DueDate;
    if (cbSortBy != nullptr)
    {
        if (cbSortBy->SelectedIndex == 1) key = OrderSortKey::FinalPrice;
        else if (cbSortBy->SelectedIndex == 2) key = OrderSortKey::Id;
    }

    int algo = (cbSortAlgo != nullptr) ? cbSortAlgo->SelectedIndex : 0;
    switch (algo)
    {
    case 0: Sorting::HeapSortOrders(arr, key); break;      // базовий
    case 1: Sorting::QuickSortOrders(arr, key); break;
    case 2: Sorting::MergeSortOrders(arr, key); break;
    case 3: Sorting::InsertionSortOrders(arr, key); break;
    case 4: Sorting::BubbleSortOrders(arr, key); break;
    default: Sorting::HeapSortOrders(arr, key); break;
    }

    viewOrders = gcnew System::Collections::Generic::List<Order^>(arr);
    FillGrid();
}
void AdminForm::OnSortCompare(Object^, EventArgs^)
{
    // Передамо у вікно порівняння поточне (виділене) замовлення,
    // щоб тестові дані базувалися на реальному записі з таблиці.
    Order^ src = nullptr;
    try
    {
        if (grid != nullptr && grid->SelectedRows->Count > 0)
        {
            DataGridViewRow^ row = grid->SelectedRows[0];
            int id = Int32::Parse((String^)row->Cells["Id"]->Value);
            src = (heap != nullptr) ? heap->FindById(id) : nullptr;
        }
    }
    catch (Exception^)
    {
        src = nullptr;
    }

    SortCompareForm^ f = gcnew SortCompareForm(src);
    f->ShowDialog(this);
}

}
