#pragma once

#using <System.dll>
#using <System.Drawing.dll>
#using <System.Windows.Forms.dll>

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace System::Reflection;

namespace BikeServiceHeapSort {

public ref class Theme abstract sealed
{
public:
    static Color Bg() { return Color::FromArgb(245, 247, 250); }          // #F5F7FA
    static Color BgBlue() { return Color::FromArgb(245, 248, 255); }
    static Color BgGreen() { return Color::FromArgb(244, 251, 246); }
    static Color BgPurple() { return Color::FromArgb(248, 245, 255); }
    static Color BgOrange() { return Color::FromArgb(255, 249, 240); }
    static Color Surface() { return Color::FromArgb(255, 255, 255); }     // white
    static Color Text() { return Color::FromArgb(23, 30, 45); }           // dark
    static Color Muted() { return Color::FromArgb(90, 98, 112); }         // gray text
    static Color Border() { return Color::FromArgb(220, 225, 235); }      // subtle border

    static Color Blue() { return Color::FromArgb(45, 108, 223); }         // primary
    static Color Green() { return Color::FromArgb(46, 173, 103); }        // success
    static Color Orange() { return Color::FromArgb(245, 158, 11); }       // warning
    static Color Red() { return Color::FromArgb(239, 68, 68); }           // danger
    static Color Purple() { return Color::FromArgb(124, 58, 237); }       // accent
    static Color Teal() { return Color::FromArgb(20, 184, 166); }         // accent

    static void ApplyForm(Form^ f, Color bg)
    {
        if (f == nullptr) return;
        f->BackColor = bg;
        f->Font = gcnew Drawing::Font("Segoe UI", 10.0f, FontStyle::Regular, GraphicsUnit::Point);
        f->ForeColor = Text();

        // Keep layout predictable (helps with clipping / DPI differences).
        f->AutoScaleMode = AutoScaleMode::Font;
        f->AutoSize = false;
        f->Padding = Padding(0);
    }

public:
    static void StyleButtonCommon(Button^ b)
    {
        if (b == nullptr) return;
        b->FlatStyle = FlatStyle::Flat;
        b->FlatAppearance->BorderSize = 0;
        b->UseVisualStyleBackColor = false;
        b->Cursor = Cursors::Hand;
        b->Font = gcnew Drawing::Font("Segoe UI Semibold", 10.0f, FontStyle::Bold, GraphicsUnit::Point);

        // Prevent tiny/uneven buttons and text clipping.
        b->AutoSize = false;
        b->Height = 38;
        b->MinimumSize = Drawing::Size(0, 38);
        b->Padding = Padding(12, 0, 12, 0);
        b->TextAlign = ContentAlignment::MiddleCenter;
    }

    static void StyleTitle(Label^ lbl)
    {
        if (lbl == nullptr) return;
        lbl->ForeColor = Text();
        lbl->Font = gcnew Drawing::Font("Segoe UI Semibold", 24.0f, FontStyle::Bold, GraphicsUnit::Point);
    }

    static void StyleHint(Label^ lbl)
    {
        if (lbl == nullptr) return;
        lbl->ForeColor = Muted();
        lbl->Font = gcnew Drawing::Font("Segoe UI", 9.0f, FontStyle::Regular, GraphicsUnit::Point);
    }

    static void StylePrimary(Button^ b, Color accent)
    {
        if (b == nullptr) return;
        StyleButtonCommon(b);
        b->BackColor = accent;
        b->ForeColor = Color::White;
        b->FlatAppearance->MouseOverBackColor = ControlPaint::Light(accent, 0.15f);
        b->FlatAppearance->MouseDownBackColor = ControlPaint::Dark(accent, 0.10f);
    }

    static void StyleSecondary(Button^ b)
    {
        if (b == nullptr) return;
        StyleButtonCommon(b);
        b->BackColor = Color::FromArgb(235, 238, 245);
        b->ForeColor = Text();
        b->FlatAppearance->MouseOverBackColor = Color::FromArgb(225, 229, 238);
        b->FlatAppearance->MouseDownBackColor = Color::FromArgb(215, 220, 232);
    }

    static void StyleDanger(Button^ b)
    {
        if (b == nullptr) return;
        StylePrimary(b, Red());
    }

    static void StyleInput(Control^ c)
    {
        if (c == nullptr) return;
        c->BackColor = Surface();
        c->ForeColor = Text();
        c->Font = gcnew Drawing::Font("Segoe UI", 10.0f, FontStyle::Regular, GraphicsUnit::Point);
    }

    static void StyleGrid(DataGridView^ g, Color header)
    {
        if (g == nullptr) return;

        g->BackgroundColor = Surface();
        g->BorderStyle = BorderStyle::FixedSingle;
        g->GridColor = Border();
        g->EnableHeadersVisualStyles = false;
        g->ColumnHeadersDefaultCellStyle->BackColor = header;
        g->ColumnHeadersDefaultCellStyle->ForeColor = Color::White;
        g->ColumnHeadersDefaultCellStyle->Font = gcnew Drawing::Font("Segoe UI Semibold", 9.5f, FontStyle::Bold, GraphicsUnit::Point);
        g->ColumnHeadersDefaultCellStyle->WrapMode = DataGridViewTriState::True;
        g->ColumnHeadersHeightSizeMode = DataGridViewColumnHeadersHeightSizeMode::AutoSize;
        g->DefaultCellStyle->SelectionBackColor = Color::FromArgb(210, 225, 245);
        g->DefaultCellStyle->SelectionForeColor = Text();
        g->DefaultCellStyle->Font = gcnew Drawing::Font("Segoe UI", 9.5f, FontStyle::Regular, GraphicsUnit::Point);
        g->DefaultCellStyle->WrapMode = DataGridViewTriState::False;
        g->RowTemplate->Height = 28;
        g->RowHeadersVisible = true;

        // Reduce flicker (set protected DoubleBuffered via reflection)
        try {
            PropertyInfo^ p = DataGridView::typeid->GetProperty("DoubleBuffered",
                BindingFlags::NonPublic | BindingFlags::Instance);
            if (p != nullptr) p->SetValue(g, true, nullptr);
        } catch (...) {}
    }

private:
    // Keep helpers above callable from forms; reserve this section for internal-only code if needed later.
};

} // namespace
