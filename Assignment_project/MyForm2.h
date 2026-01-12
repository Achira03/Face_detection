#pragma once

#include <cstdlib>

namespace Assignment_project {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace System::IO;
	using namespace System::Collections::Generic; // ⭐ สำคัญ! ต้องใช้สำหรับสร้าง List

	public ref class MyForm2 : public System::Windows::Forms::Form
	{
	public:
		MyForm2(void)
		{
			InitializeComponent();
			InitGame();
		}

	protected:
		~MyForm2()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		// --- ตัวแปรสำหรับ Logic เกม ---
		int score;
		int speed;
		Random^ rng;

		// ⭐ เปลี่ยนจาก fallingFruit ตัวเดียว เป็น "รายการผลไม้"
		List<System::Windows::Forms::PictureBox^>^ fruits;

		int spawnTimer; // ตัวนับเวลาสำหรับปล่อยผลไม้ใหม่

		// --- Controls ---
	private: System::Windows::Forms::PictureBox^ playerBasket;
		   // private: System::Windows::Forms::PictureBox^ fallingFruit; // ❌ ไม่ใช้ตัวนี้แล้ว
	private: System::Windows::Forms::Label^ lblScore;
	private: System::Windows::Forms::Timer^ gameTimer;
	private: System::Windows::Forms::Button^ btnExit;
	private: System::ComponentModel::IContainer^ components;

#pragma region Windows Form Designer generated code
		   void InitializeComponent(void)
		   {
			   this->components = (gcnew System::ComponentModel::Container());
			   this->playerBasket = (gcnew System::Windows::Forms::PictureBox());
			   this->lblScore = (gcnew System::Windows::Forms::Label());
			   this->gameTimer = (gcnew System::Windows::Forms::Timer(this->components));
			   this->btnExit = (gcnew System::Windows::Forms::Button());
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->playerBasket))->BeginInit();
			   this->SuspendLayout();
			   // 
			   // playerBasket
			   // 
			   this->playerBasket->BackColor = System::Drawing::Color::Transparent;
			   this->playerBasket->SizeMode = System::Windows::Forms::PictureBoxSizeMode::StretchImage;
			   this->playerBasket->Size = System::Drawing::Size(300, 200);
			   this->playerBasket->Location = System::Drawing::Point(450, 500);
			   this->playerBasket->Name = L"playerBasket";
			   this->playerBasket->TabIndex = 0;
			   this->playerBasket->TabStop = false;
			   // 
			   // lblScore
			   // 
			   this->lblScore->AutoSize = true;
			   this->lblScore->BackColor = System::Drawing::Color::Transparent;
			   this->lblScore->Font = (gcnew System::Drawing::Font(L"Segoe UI", 24, System::Drawing::FontStyle::Bold));
			   this->lblScore->ForeColor = System::Drawing::Color::DarkGreen;
			   this->lblScore->Location = System::Drawing::Point(20, 20);
			   this->lblScore->Name = L"lblScore";
			   this->lblScore->Size = System::Drawing::Size(171, 54);
			   this->lblScore->TabIndex = 2;
			   this->lblScore->Text = L"Score: 0";
			   // 
			   // gameTimer
			   // 
			   this->gameTimer->Enabled = true;
			   this->gameTimer->Interval = 20;
			   this->gameTimer->Tick += gcnew System::EventHandler(this, &MyForm2::gameTimer_Tick);
			   // 
			   // btnExit
			   // 
			   this->btnExit->BackColor = System::Drawing::Color::Red;
			   this->btnExit->Font = (gcnew System::Drawing::Font(L"Segoe UI", 16, System::Drawing::FontStyle::Bold));
			   this->btnExit->ForeColor = System::Drawing::Color::White;
			   this->btnExit->Location = System::Drawing::Point(400, 600);
			   this->btnExit->Name = L"btnExit";
			   this->btnExit->Size = System::Drawing::Size(150, 60);
			   this->btnExit->TabIndex = 3;
			   this->btnExit->Text = L"EXIT";
			   this->btnExit->UseVisualStyleBackColor = false;
			   this->btnExit->Click += gcnew System::EventHandler(this, &MyForm2::btnExit_Click);
			   // 
			   // MyForm2
			   // 
			   this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			   this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			   this->BackColor = System::Drawing::Color::WhiteSmoke;
			   this->ClientSize = System::Drawing::Size(982, 653);
			   this->Controls->Add(this->btnExit);
			   this->Controls->Add(this->lblScore);
			   this->Controls->Add(this->playerBasket);
			   this->DoubleBuffered = true;
			   this->Name = L"MyForm2";
			   this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			   this->Text = L"Game Therapy - Catch the Fruit";
			   this->WindowState = System::Windows::Forms::FormWindowState::Maximized;
			   this->Load += gcnew System::EventHandler(this, &MyForm2::MyForm2_Load);
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->playerBasket))->EndInit();
			   this->ResumeLayout(false);
			   this->PerformLayout();

		   }
#pragma endregion

		   // =========================================================
		   // ⭐ ส่วน Logic เกม ⭐
		   // =========================================================

	private:
		void InitGame() {
			rng = gcnew Random();
			score = 0;
			speed = 8;
			spawnTimer = 0;
			lblScore->Text = "Score: " + score;

			// สร้าง List ใหม่
			fruits = gcnew List<System::Windows::Forms::PictureBox^>();

			// เคลียร์ของเก่าบนหน้าจอทิ้ง (กรณีเล่นรอบ 2)
			// (โค้ดส่วนนี้อาจซับซ้อนหน่อย แต่เพื่อให้ชัวร์ว่าของเก่าหายหมด)
			for (int i = this->Controls->Count - 1; i >= 0; i--) {
				if (this->Controls[i]->Tag == "Fruit" || this->Controls[i]->Tag == "Bomb") {
					this->Controls->RemoveAt(i);
				}
			}

			System::Windows::Forms::Cursor::Hide();
			gameTimer->Start();

			// เริ่มเกมมา ปล่อยลูกแรกเลย
			CreateNewObject();
		}

		void SetImageSafe(System::Windows::Forms::PictureBox^ pb, System::String^ fileName, System::Drawing::Color fallbackColor) {
			if (System::IO::File::Exists(fileName)) {
				pb->Image = Image::FromFile(fileName);
			}
			else {
				pb->Image = nullptr;
				pb->BackColor = fallbackColor;
			}
		}

		void UpdateLayout() {
			int screenH = this->ClientSize.Height;
			int screenW = this->ClientSize.Width;

			playerBasket->Top = screenH - playerBasket->Height - 100;
			btnExit->Top = screenH - btnExit->Height - 20;
			btnExit->Left = (screenW - btnExit->Width) / 2;
		}

		// ⭐ ฟังก์ชันสร้างวัตถุใหม่ (New Fruit/Bomb)
		void CreateNewObject() {
			PictureBox^ newObj = gcnew PictureBox();
			newObj->SizeMode = System::Windows::Forms::PictureBoxSizeMode::StretchImage;
			newObj->Size = System::Drawing::Size(150, 150); // ปรับขนาดตามชอบ (ลดลงนิดนึงเพราะมาหลายลูก)
			newObj->BackColor = System::Drawing::Color::Transparent;
			newObj->Top = -150; // เริ่มต้นเหนือจอ

			// สุ่มตำแหน่ง X
			int maxX = this->ClientSize.Width - newObj->Width;
			if (maxX <= 0) maxX = 1;
			newObj->Left = rng->Next(0, maxX);

			// สุ่มประเภท (ระเบิด 20%, ผลไม้ 80%)
			int typeChance = rng->Next(0, 10);

			if (typeChance < 2) {
				// เป็นระเบิด
				SetImageSafe(newObj, "bomb.png", System::Drawing::Color::Black);
				newObj->Tag = "Bomb"; // ⭐ แปะป้ายว่านี่คือระเบิด
			}
			else {
				// เป็นผลไม้
				int colorRand = rng->Next(0, 3);
				if (colorRand == 0) SetImageSafe(newObj, "fruit1.png", System::Drawing::Color::Red);
				else if (colorRand == 1) SetImageSafe(newObj, "fruit2.png", System::Drawing::Color::Orange);
				else SetImageSafe(newObj, "fruit3.png", System::Drawing::Color::Green);

				newObj->Tag = "Fruit"; // ⭐ แปะป้ายว่านี่คือผลไม้
			}

			// เพิ่มลงหน้าจอ และ เพิ่มลง List
			this->Controls->Add(newObj);
			fruits->Add(newObj);
		}

		void GameOver() {
			gameTimer->Stop();
			System::Windows::Forms::Cursor::Show();
			MessageBox::Show("Game Over!\nYour Score: " + score, "Game Over", MessageBoxButtons::OK, MessageBoxIcon::Error);
			this->Close();
		}

		System::Void MyForm2_Load(System::Object^ sender, System::EventArgs^ e) {
			try {
				System::String^ bgPath = "bg.jpg";
				if (System::IO::File::Exists(bgPath)) {
					this->BackgroundImage = Image::FromFile(bgPath);
					this->BackgroundImageLayout = System::Windows::Forms::ImageLayout::Stretch;
				}
			}
			catch (System::Exception^ ex) {}

			SetImageSafe(playerBasket, "basket.png", System::Drawing::Color::DodgerBlue);
			UpdateLayout();
		}

		System::Void gameTimer_Tick(System::Object^ sender, System::EventArgs^ e) {

			// --- 1. ขยับตะกร้า ---
			System::Drawing::Point cursorPoint = this->PointToClient(System::Windows::Forms::Cursor::Current->Position);
			int targetX = cursorPoint.X - (playerBasket->Width / 2);

			if (targetX < 0) targetX = 0;
			if (targetX > this->ClientSize.Width - playerBasket->Width)
				targetX = this->ClientSize.Width - playerBasket->Width;

			playerBasket->Left = targetX;
			playerBasket->Top = this->ClientSize.Height - playerBasket->Height - 100;
			btnExit->Top = this->ClientSize.Height - btnExit->Height - 20;
			btnExit->Left = (this->ClientSize.Width - btnExit->Width) / 2;

			// --- 2. ระบบ Spawn ของใหม่ ---
			spawnTimer++;
			// ทุกๆ 40 ticks (ประมาณเกือบ 1 วินาที) ให้ปล่อยลูกใหม่
			// ยิ่งคะแนนเยอะ ยิ่งปล่อยถี่ขึ้น (ลดตัวเลข 40 ลง)
			int spawnRate = 40 - (score / 10);
			if (spawnRate < 10) spawnRate = 10; // เร็วสุดคือปล่อยทุก 0.2 วิ

			if (spawnTimer >= spawnRate) {
				CreateNewObject();
				spawnTimer = 0;
			}

			// --- 3. วนลูปจัดการผลไม้ทุกลูกใน List ---
			// (ต้องวนลูปจากหลังมาหน้า เพื่อให้ลบของออกจาก List ได้อย่างปลอดภัย)
			for (int i = fruits->Count - 1; i >= 0; i--) {

				PictureBox^ obj = fruits[i];
				obj->Top += speed; // ขยับลง

				// --- เช็คชนตะกร้า ---
				if (playerBasket->Bounds.IntersectsWith(obj->Bounds)) {
					if (obj->Tag == "Bomb") {
						GameOver(); // ชนระเบิด -> จบเกม
						return;
					}
					else {
						// ชนผลไม้ -> ได้แต้ม + ลบรูปทิ้ง
						score++;
						lblScore->Text = "Score: " + score;

						// ลบจากหน้าจอ
						this->Controls->Remove(obj);
						// ลบจาก List
						fruits->RemoveAt(i);

						// เพิ่มความเร็วรวม
						if (score % 10 == 0) speed++;
					}
				}
				// --- เช็คตกพื้น ---
				else if (obj->Top > this->ClientSize.Height) {
					if (obj->Tag == "Bomb") {
						// ระเบิดตกพื้น -> รอดตัว (ลบทิ้งเฉยๆ)
						this->Controls->Remove(obj);
						fruits->RemoveAt(i);
					}
					else {
						// ผลไม้ตกพื้น -> จบเกม
						GameOver();
						return;
					}
				}
			}
		}

		System::Void btnExit_Click(System::Object^ sender, System::EventArgs^ e) {
			gameTimer->Stop();
			System::Windows::Forms::Cursor::Show();
			this->Close();
		}
	};
}