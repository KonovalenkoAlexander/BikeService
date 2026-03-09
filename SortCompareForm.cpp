#using <System.dll>
#using <System.Windows.Forms.dll>
#using <System.Drawing.dll>

#include "SortCompareForm.h"
#include "Sorting.h"

#include "Storage.h"

#include "Theme.h"

using namespace System;
using namespace System::Windows::Forms;

namespace BikeServiceHeapSort {

// ================= Допоміжні функції для формування тестового масиву =================
// Вимога курсового: дані для порівняння сортувань не повинні бути випадковими "з повітря",
// а мають базуватися на реальному записі (наприклад, телефон клієнта у замовленні).
//
// Алгоритм генерації:
// 1) Беремо один номер телефону (рядок), залишаємо лише цифри.
// 2) Для кожного i (0..N-1) модифікуємо ОДНУ цифру номера:
//    - позиція вибирається з кінця до початку (останній символ, передостанній, ...), циклічно.
//    - значення цифри збільшуємо на shift = (i / len) + 1 (по колу 0..9).
// 3) Щоб вмістити ключ в Int32, беремо "числову основу" з останніх 9 цифр і домішуємо
//    позицію/shift через просте змішування (щоб значення були різні навіть при зміні
//    старших цифр, що не потрапляють в останні 9).
static array<int>^ BuildDatasetFromPhone(String^ phone, int n)
{
    // 1) Витягуємо лише цифри
    System::Collections::Generic::List<int>^ digits = gcnew System::Collections::Generic::List<int>();
    if (phone != nullptr)
    {
        for each (Char ch in phone)
        {
            if (Char::IsDigit(ch)) digits->Add((int)(ch - L'0'));
        }
    }

    // Якщо телефону нема/порожній — робимо fallback на Random, щоб форма не падала.
    if (digits->Count == 0)
    {
        Random^ rnd = gcnew Random();
        array<int>^ a = gcnew array<int>(n);
        for (int i = 0; i < n; i++) a[i] = rnd->Next();
        return a;
    }

    int len = digits->Count;

    // 2) Базове число з останніх 9 цифр (щоб гарантовано вмістилось в Int32)
    int start = Math::Max(0, len - 9);
    int base9 = 0;
    for (int i = start; i < len; i++)
        base9 = base9 * 10 + digits[i];

    // 10^k для швидкого перерахунку зміни однієї цифри в останніх 9
    array<int>^ pow10 = gcnew array<int>(9);
    pow10[0] = 1;
    for (int i = 1; i < 9; i++) pow10[i] = pow10[i - 1] * 10;

    array<int>^ out = gcnew array<int>(n);
    for (int idx = 0; idx < n; idx++)
    {
        // Позиція цифри, яку змінюємо: з кінця до початку (0 = остання цифра)
        int posFromEnd = idx % len;
        int p = (len - 1) - posFromEnd; // індекс у digits

        // Наскільки "зсунути" цифру (1,2,3...) — після повного проходу по довжині
        int shift = (idx / len) + 1;

        int oldD = digits[p];
        int newD = (oldD + shift) % 10;

        // Основа ключа — base9, але якщо змінена цифра потрапляє в останні 9,
        // можна швидко скоригувати це число.
        unsigned int h = (unsigned int)base9;
        if (p >= len - 9)
        {
            int power = (len - 1) - p; // 0..8
            int delta = (newD - oldD) * pow10[power];
            h = (unsigned int)(base9 + delta);
        }

        // Домішка, щоб ключі були різні і при зміні старших цифр (які не входять в base9)
        h ^= (unsigned int)((posFromEnd + 1) * 0x9E3779B9u);
        h += (unsigned int)(shift * 1013904223u);
        h ^= (unsigned int)newD * 0x85EBCA6Bu;

        // Невеличка "лавина" (avalanche) для кращого розсіювання
        h ^= h >> 16;
        h *= 0x7FEB352Du;
        h ^= h >> 15;
        h *= 0x846CA68Bu;
        h ^= h >> 16;

        out[idx] = (int)(h & 0x7FFFFFFF); // позитивне Int32
    }
    return out;
}

SortCompareForm::SortCompareForm()
{
    _baseOrder = nullptr;
    InitializeComponent();
}

SortCompareForm::SortCompareForm(Order^ baseOrder)
{
    _baseOrder = baseOrder;
    InitializeComponent();
}

void SortCompareForm::InitializeComponent()
{
    this->Text = L"Порівняння алгоритмів сортування";
    this->Width = 820;
    this->Height = 520;
    this->StartPosition = FormStartPosition::CenterParent;

    lblTitle = gcnew Label();
    lblTitle->Text = L"Порівняння сортувань (HeapSort - базовий)";
    lblTitle->Font = gcnew System::Drawing::Font("Segoe UI", 12, System::Drawing::FontStyle::Bold);
    lblTitle->AutoSize = true;
    lblTitle->Left = 20;
    lblTitle->Top = 5;

    lblBase = gcnew Label();
    lblBase->AutoSize = true;
    lblBase->Left = 20;
    lblBase->Top = 32;
    lblBase->Text = (_baseOrder != nullptr)
        ? String::Format(L"Джерело даних: ID={0}, {1}, {2}", _baseOrder->Id, _baseOrder->ClientName, _baseOrder->Phone)
        : L"Джерело даних: буде використано перше замовлення з таблиці (якщо існує).";

    lblN = gcnew Label();
    lblN->Text = L"Розмір масиву (N):";
    lblN->AutoSize = true;
    lblN->Left = 20;
    lblN->Top = 82;

    nudN = gcnew NumericUpDown();
    nudN->Left = 170;
    nudN->Top = 77;
    nudN->Width = 120;
    nudN->Minimum = 100;
    nudN->Maximum = 500000;
    nudN->Increment = 100;
    nudN->Value = 20000;

    lblRepeats = gcnew Label();
    lblRepeats->Text = L"Повторів:";
    lblRepeats->AutoSize = true;
    lblRepeats->Left = 320;
    lblRepeats->Top = 82;

    nudRepeats = gcnew NumericUpDown();
    nudRepeats->Left = 390;
    nudRepeats->Top = 77;
    nudRepeats->Width = 80;
    nudRepeats->Minimum = 1;
    nudRepeats->Maximum = 20;
    nudRepeats->Value = 3;

    btnRun = gcnew Button();
    btnRun->Text = L"Запустити тест";
    btnRun->Left = 500;
    btnRun->Top = 75;
    btnRun->Width = 140;
    btnRun->Click += gcnew EventHandler(this, &SortCompareForm::OnRun);

    lblNote = gcnew Label();
    lblNote->Text = L"Час у мс. Кожен алгоритм отримує однакові дані (копія масиву).\r\n"
        L"Масив генерується з одного номера телефону: змінюємо цифри з кінця до початку.";
    lblNote->AutoSize = true;
    lblNote->Left = 20;
    lblNote->Top = 112;

    grid = gcnew DataGridView();
    grid->Left = 20;
    grid->Top = 150;
    grid->Width = 760;
    grid->Height = 305;
    grid->AllowUserToAddRows = false;
    grid->ReadOnly = true;
    grid->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
    grid->Columns->Add("Algo", L"Алгоритм");
    grid->Columns->Add("Time", L"Час (мс)");

    this->Controls->Add(lblTitle);
    this->Controls->Add(lblBase);
    this->Controls->Add(lblN);
    this->Controls->Add(nudN);
    this->Controls->Add(lblRepeats);
    this->Controls->Add(nudRepeats);
    this->Controls->Add(btnRun);
    this->Controls->Add(lblNote);
    this->Controls->Add(grid);

    /* THEME_APPLIED */
    Theme::ApplyForm(this, Theme::BgPurple());
    Theme::StyleTitle(lblTitle);
    Theme::StyleHint(lblBase);
    Theme::StyleHint(lblNote);

    Theme::StylePrimary(btnRun, Theme::Blue());
        Theme::StyleGrid(grid, Theme::Purple());

}

void SortCompareForm::OnRun(Object^, EventArgs^)
{
    int n = (int)nudN->Value;
    int reps = (int)nudRepeats->Value;

    // Якщо форма відкрита з адмін-панелі і було обране замовлення — _baseOrder вже є.
    // Якщо ні — беремо перше замовлення з файлу orders.bin (щоб "джерело" було реальним).
    Order^ src = _baseOrder;
    if (src == nullptr)
    {
        try
        {
            BinaryHeap^ heap = Storage::LoadOrdersHeap();
            if (heap != nullptr && heap->Count > 0)
                src = heap->Peek(); // найраніше по DueDate (корінь мін-heap)
        }
        catch (Exception^)
        {
            src = nullptr;
        }
    }

    String^ phone = (src != nullptr ? src->Phone : nullptr);
    array<int>^ baseArr = BuildDatasetFromPhone(phone, n);

    // Показуємо користувачу, який запис став джерелом для генерації.
    if (src != nullptr)
        lblBase->Text = String::Format(L"Джерело даних: ID={0}, {1}, {2}", src->Id, src->ClientName, src->Phone);
    else
        lblBase->Text = L"Джерело даних: (немає замовлень) використано випадкові числа";

    grid->Rows->Clear();

    // HeapSort
    System::Diagnostics::Stopwatch^ sw = gcnew System::Diagnostics::Stopwatch();
    sw->Start();
    for (int r = 0; r < reps; r++)
    {
        array<int>^ a = (array<int>^)baseArr->Clone();
        Sorting::HeapSort(a);
    }
    sw->Stop();
    grid->Rows->Add(L"HeapSort (пірамідальне, базове)", sw->ElapsedMilliseconds.ToString());

    // QuickSort
    sw = gcnew System::Diagnostics::Stopwatch();
    sw->Start();
    for (int r = 0; r < reps; r++)
    {
        array<int>^ a = (array<int>^)baseArr->Clone();
        Sorting::QuickSort(a);
    }
    sw->Stop();
    grid->Rows->Add("QuickSort", sw->ElapsedMilliseconds.ToString());

    // MergeSort
    sw = gcnew System::Diagnostics::Stopwatch();
    sw->Start();
    for (int r = 0; r < reps; r++)
    {
        array<int>^ a = (array<int>^)baseArr->Clone();
        Sorting::MergeSort(a);
    }
    sw->Stop();
    grid->Rows->Add("MergeSort", sw->ElapsedMilliseconds.ToString());

    // InsertionSort
    sw = gcnew System::Diagnostics::Stopwatch();
    sw->Start();
    for (int r = 0; r < reps; r++)
    {
        array<int>^ a = (array<int>^)baseArr->Clone();
        Sorting::InsertionSort(a);
    }
    sw->Stop();
    grid->Rows->Add("InsertionSort", sw->ElapsedMilliseconds.ToString());

    // BubbleSort
    sw = gcnew System::Diagnostics::Stopwatch();
    sw->Start();
    for (int r = 0; r < reps; r++)
    {
        array<int>^ a = (array<int>^)baseArr->Clone();
        Sorting::BubbleSort(a);
    }
    sw->Stop();
    grid->Rows->Add(L"BubbleSort (повільне)", sw->ElapsedMilliseconds.ToString());
}

}
