#include "Form1.h"

using namespace System;
using namespace System::Windows::Forms;

[STAThread]
// แก้ไขจุดที่ 1: ใช้ cli::array แทน array เฉยๆ
// แก้ไขจุดที่ 2: ใช้ System::String แทน String เฉยๆ
void main(cli::array<System::String^>^ args)
{
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);

    // เรียกใช้ Form1 จาก namespace Assignment_project
    Assignment_project::Form1 form;
    Application::Run(% form);
}