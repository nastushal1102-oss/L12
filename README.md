# Лабораторна робота №12: Опрацювання двозв’язних списків у середовищі Visual Studio (C++/CLI Windows Forms)

**Виконала:** Лучко Анастасія Дмитрівна, студентка групи [4COM]  
**Варіант:** №7 

---

## 🎯 Мета роботи
Навчитися створювати, заповнювати та модифікувати лінійні двозв’язні списки за допомогою контейнера `std::list` і двонаправлених ітераторів у середовищі MS Visual Studio C++/CLI (Windows Forms) із виведенням початкового та зміненого списків у віконних елементах керування.

## 📋 Завдання (Варіант №7)
<img width="811" height="45" alt="image" src="https://github.com/user-attachments/assets/3b832698-9459-44e9-8648-b576f3ce12a8" />


---

## 📸 Робота програми та опис інтерфейсу

### 1. Початковий вигляд форми та введення чисел
<img width="955" height="522" alt="image" src="https://github.com/user-attachments/assets/58e5d8b3-adb0-4b44-a36b-102dc8f709aa" />


### 2. Результат обробки двозв’язного списку
<img width="1007" height="612" alt="Снимок экрана 2026-12-07 224406" src="https://github.com/user-attachments/assets/4e8c8b4c-477e-45d9-9b8f-67a9dbace70c" />


---

## 💻 Основний фрагмент коду

```cpp
#pragma once
#include <list>
#include <iterator>
```

```cpp
private: System::Void button1_Click(System::Object^ sender, System::EventArgs^ e) {
    listBox1->Items->Clear();
    listBox2->Items->Clear();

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

    auto it = myList.begin();
    if (it != myList.end()) {
        ++it;
    }

    while (it != myList.end()) {
        if (*it >= 10.0 && *it <= 20.0) {
            myList.erase(std::prev(it));
        }
        ++it;
    }

    for (double x : myList) {
        listBox2->Items->Add(x.ToString());
    }
}
```

---

## 📝 Висновки
Під час виконання лабораторної роботи №12 у середовищі MS Visual Studio C++/CLI (Windows Forms) я реалізувала програму для опрацювання лінійного двозв’язного списку дійсних чисел `std::list<double>` за варіантом №7. Я закріпила навички роботи з двонаправленими ітераторами, функцією `std::prev()` та методом `erase()` для коректного вилучення попереднього елемента за заданою умовою, а також поєднання нативних контейнерів C++ із графічним інтерфейсом Windows Forms.
