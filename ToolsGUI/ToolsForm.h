#pragma once

namespace ToolsGUI {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Summary for ToolsForm
	/// </summary>
	public ref class ToolsForm : public System::Windows::Forms::Form
	{
	public:
		ToolsForm(void)
		{
			InitializeComponent();
			//
			//TODO: Add the constructor code here
			//
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~ToolsForm()
		{
			if (components)
			{
				delete components;
			}
		}
	public: System::Windows::Forms::CheckBox^ checkBoxFighters;
	public: System::Windows::Forms::CheckBox^ checkBoxWindow;
	protected:




	private:
		/// <summary>
		/// Required designer variable.
		/// </summary>
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			this->checkBoxFighters = (gcnew System::Windows::Forms::CheckBox());
			this->checkBoxWindow = (gcnew System::Windows::Forms::CheckBox());
			this->SuspendLayout();
			// 
			// checkBoxFighters
			// 
			this->checkBoxFighters->AutoSize = true;
			this->checkBoxFighters->Location = System::Drawing::Point(28, 28);
			this->checkBoxFighters->Name = L"checkBoxFighters";
			this->checkBoxFighters->Size = System::Drawing::Size(329, 17);
			this->checkBoxFighters->TabIndex = 0;
			this->checkBoxFighters->Text = L"Render 100 instanced fighters with Sobel edge detection shader";
			this->checkBoxFighters->UseVisualStyleBackColor = true;
			// 
			// checkBoxWindow
			// 
			this->checkBoxWindow->AutoSize = true;
			this->checkBoxWindow->Location = System::Drawing::Point(28, 51);
			this->checkBoxWindow->Name = L"checkBoxWindow";
			this->checkBoxWindow->Size = System::Drawing::Size(118, 17);
			this->checkBoxWindow->TabIndex = 1;
			this->checkBoxWindow->Text = L"Render red window";
			this->checkBoxWindow->UseVisualStyleBackColor = true;
			// 
			// ToolsForm
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(394, 111);
			this->ControlBox = false;
			this->Controls->Add(this->checkBoxWindow);
			this->Controls->Add(this->checkBoxFighters);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedToolWindow;
			this->Name = L"ToolsForm";
			this->Text = L"ToolsForm";
			this->TopMost = true;
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	};
}
