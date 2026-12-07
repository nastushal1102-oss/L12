#pragma once
#include <list>
#include <iterator>

namespace L12 {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Сводка для MyForm
	/// </summary>
	public ref class MyForm : public System::Windows::Forms::Form
	{
	public:
		MyForm(void)
		{
			InitializeComponent();
			//
			//TODO: добавьте код конструктора
			//
		}

	protected:
		/// <summary>
		/// Освободить все используемые ресурсы.
		/// </summary>
		~MyForm()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ label1;
	protected:
	private: System::Windows::Forms::TextBox^ textBox1;
	private: System::Windows::Forms::ListBox^ listBox1;
	private: System::Windows::Forms::ListBox^ listBox2;
	private: System::Windows::Forms::Button^ button1;

	private:
		/// <summary>
		/// Обязательная переменная конструктора.
		/// </summary>
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Требуемый метод для поддержки конструктора — не изменяйте 
		/// содержимое этого метода с помощью редактора кода.
		/// </summary>
		void InitializeComponent(void)
		{
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->textBox1 = (gcnew System::Windows::Forms::TextBox());
			this->listBox1 = (gcnew System::Windows::Forms::ListBox());
			this->listBox2 = (gcnew System::Windows::Forms::ListBox());
			this->button1 = (gcnew System::Windows::Forms::Button());
			this->SuspendLayout();
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Location = System::Drawing::Point(189, 68);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(198, 16);
			this->label1->TabIndex = 0;
			this->label1->Text = L"Введіть список дійсних чисел";
			// 
			// textBox1
			// 
			this->textBox1->Location = System::Drawing::Point(402, 65);
			this->textBox1->Name = L"textBox1";
			this->textBox1->Size = System::Drawing::Size(230, 22);
			this->textBox1->TabIndex = 1;
			// 
			// listBox1
			// 
			this->listBox1->FormattingEnabled = true;
			this->listBox1->ItemHeight = 16;
			this->listBox1->Location = System::Drawing::Point(110, 143);
			this->listBox1->Name = L"listBox1";
			this->listBox1->Size = System::Drawing::Size(301, 196);
			this->listBox1->TabIndex = 2;
			this->listBox1->SelectedIndexChanged += gcnew System::EventHandler(this, &MyForm::listBox1_SelectedIndexChanged);
			// 
			// listBox2
			// 
			this->listBox2->FormattingEnabled = true;
			this->listBox2->ItemHeight = 16;
			this->listBox2->Location = System::Drawing::Point(438, 143);
			this->listBox2->Name = L"listBox2";
			this->listBox2->Size = System::Drawing::Size(322, 196);
			this->listBox2->TabIndex = 3;
			// 
			// button1
			// 
			this->button1->Location = System::Drawing::Point(315, 371);
			this->button1->Name = L"button1";
			this->button1->Size = System::Drawing::Size(231, 51);
			this->button1->TabIndex = 4;
			this->button1->Text = L"Обчислити";
			this->button1->UseVisualStyleBackColor = true;
			this->button1->Click += gcnew System::EventHandler(this, &MyForm::button1_Click);
			// 
			// MyForm
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(864, 458);
			this->Controls->Add(this->button1);
			this->Controls->Add(this->listBox2);
			this->Controls->Add(this->listBox1);
			this->Controls->Add(this->textBox1);
			this->Controls->Add(this->label1);
			this->Name = L"MyForm";
			this->Text = L"MyForm";
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	private: System::Void listBox1_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e) {
	}
private: System::Void button1_Click(System::Object^ sender, System::EventArgs^ e) {
	listBox1->Items->Clear();
	listBox2->Items->Clear();

	// Розбиваємо введений рядок за пробілами та комами
	array<wchar_t>^ separators = gcnew array<wchar_t>{ ' ', ';' };
	array<String^>^ tokens = textBox1->Text->Split(separators, StringSplitOptions::RemoveEmptyEntries);

	if (tokens->Length == 0) {
		MessageBox::Show("Введіть дійсні числа через пробіл!", "Помилка вводу",
			MessageBoxButtons::OK, MessageBoxIcon::Warning);
		return;
	}

	std::list<double> myList;

	for (int i = 0; i < tokens->Length; i++) {
		double val;
		// Замінюємо крапку або кому на поточний роздільник для коректного зчитування
		String^ normalized = tokens[i]->Replace(".", ",");
		if (!Double::TryParse(normalized, val)) {
			normalized = tokens[i]->Replace(",", ".");
			if (!Double::TryParse(normalized, val)) {
				MessageBox::Show("Некоректне дійсне число: " + tokens[i], "Помилка вводу",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}
		}
		myList.push_back(val);
		listBox1->Items->Add(val.ToString());
	}

	// Вилучаємо елемент ПЕРЕД кожним елементом зі значенням в інтервалі [10; 20]
	auto it = myList.begin();
	if (it != myList.end()) {
		++it; // починаємо з 2-го елемента, бо перед 1-м елементом немає попереднього
	}

	while (it != myList.end()) {
		if (*it >= 10.0 && *it <= 20.0) {
			myList.erase(std::prev(it));
		}
		++it;
	}

	// Виводимо оновлений список у listBox2
	for (double x : myList) {
		listBox2->Items->Add(x.ToString());
	}
}
};
}
