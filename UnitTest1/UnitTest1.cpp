#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab_10_2_A.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest102A
{
    Student MakeStudent(const char* prizv, unsigned kurs, int third)
    {
        Student st;
        st.prizv = prizv;
        st.kurs = kurs;
        st.spec = KN;
        st.fizyka = 3;
        st.matematyka = 3;
        st.informatyka = third;
        return st;
    }

    TEST_CLASS(UnitTest102A)
    {
    public:

        // порядок введення: Koval, Boyko, Shevchuk, Melnyk, Ivanov
        // очікуване фізичне впорядкування (курс, оцінка, прізвище за спаданням):
        //   Melnyk, Boyko, Ivanov, Shevchuk, Koval
        // очікуване індексне впорядкування (прізвище за зростанням): 3, 1, 4, 0, 2

        TEST_METHOD(Sort_ByKursThirdMarkSurnameDescending)
        {
            Student s[5] = {
                MakeStudent("Koval", 2, 4),
                MakeStudent("Boyko", 1, 5),
                MakeStudent("Shevchuk", 2, 4),
                MakeStudent("Melnyk", 1, 3),
                MakeStudent("Ivanov", 2, 3)
            };
            Sort(s, 5);
            Assert::AreEqual(std::string("Melnyk"), s[0].prizv);
            Assert::AreEqual(std::string("Boyko"), s[1].prizv);
            Assert::AreEqual(std::string("Ivanov"), s[2].prizv);
            Assert::AreEqual(std::string("Shevchuk"), s[3].prizv);
            Assert::AreEqual(std::string("Koval"), s[4].prizv);
        }

        TEST_METHOD(Sort_AlreadySorted_Unchanged)
        {
            Student s[5] = {
                MakeStudent("Melnyk", 1, 3),
                MakeStudent("Boyko", 1, 5),
                MakeStudent("Ivanov", 2, 3),
                MakeStudent("Shevchuk", 2, 4),
                MakeStudent("Koval", 2, 4)
            };
            Sort(s, 5);
            Assert::AreEqual(std::string("Melnyk"), s[0].prizv);
            Assert::AreEqual(std::string("Boyko"), s[1].prizv);
            Assert::AreEqual(std::string("Ivanov"), s[2].prizv);
            Assert::AreEqual(std::string("Shevchuk"), s[3].prizv);
            Assert::AreEqual(std::string("Koval"), s[4].prizv);
        }

        TEST_METHOD(Sort_SameKursAndMark_SurnameDescending)
        {
            Student s[3] = {
                MakeStudent("Aa", 1, 3),
                MakeStudent("Cc", 1, 3),
                MakeStudent("Bb", 1, 3)
            };
            Sort(s, 3);
            Assert::AreEqual(std::string("Cc"), s[0].prizv);
            Assert::AreEqual(std::string("Bb"), s[1].prizv);
            Assert::AreEqual(std::string("Aa"), s[2].prizv);
        }

        TEST_METHOD(Sort_OneElement)
        {
            Student s[1] = { MakeStudent("Solo", 1, 3) };
            Sort(s, 1);
            Assert::AreEqual(std::string("Solo"), s[0].prizv);
        }

        TEST_METHOD(IndexSort_Order)
        {
            Student s[5] = {
                MakeStudent("Koval", 2, 4),
                MakeStudent("Boyko", 1, 5),
                MakeStudent("Shevchuk", 2, 4),
                MakeStudent("Melnyk", 1, 3),
                MakeStudent("Ivanov", 2, 3)
            };
            int* I = IndexSort(s, 5);
            Assert::AreEqual(3, I[0]);
            Assert::AreEqual(1, I[1]);
            Assert::AreEqual(4, I[2]);
            Assert::AreEqual(0, I[3]);
            Assert::AreEqual(2, I[4]);
            delete[] I;
        }

        TEST_METHOD(IndexSort_DoesNotChangeOriginalArray)
        {
            Student s[5] = {
                MakeStudent("Koval", 2, 4),
                MakeStudent("Boyko", 1, 5),
                MakeStudent("Shevchuk", 2, 4),
                MakeStudent("Melnyk", 1, 3),
                MakeStudent("Ivanov", 2, 3)
            };
            int* I = IndexSort(s, 5);
            Assert::AreEqual(std::string("Koval"), s[0].prizv);
            Assert::AreEqual(std::string("Boyko"), s[1].prizv);
            Assert::AreEqual(std::string("Shevchuk"), s[2].prizv);
            Assert::AreEqual(std::string("Melnyk"), s[3].prizv);
            Assert::AreEqual(std::string("Ivanov"), s[4].prizv);
            delete[] I;
        }

        TEST_METHOD(IndexSort_SameKursAndMark_SurnameAscending)
        {
            Student s[3] = {
                MakeStudent("Aa", 1, 3),
                MakeStudent("Cc", 1, 3),
                MakeStudent("Bb", 1, 3)
            };
            int* I = IndexSort(s, 3);
            Assert::AreEqual(0, I[0]);
            Assert::AreEqual(2, I[1]);
            Assert::AreEqual(1, I[2]);
            delete[] I;
        }

        TEST_METHOD(IndexSort_OneElement)
        {
            Student s[1] = { MakeStudent("Solo", 1, 3) };
            int* I = IndexSort(s, 1);
            Assert::AreEqual(0, I[0]);
            delete[] I;
        }

        TEST_METHOD(BinSearch_FindsFirst)
        {
            Student s[5] = {
                MakeStudent("Melnyk", 1, 3),
                MakeStudent("Boyko", 1, 5),
                MakeStudent("Ivanov", 2, 3),
                MakeStudent("Shevchuk", 2, 4),
                MakeStudent("Koval", 2, 4)
            };
            Assert::AreEqual(0, BinSearch(s, 5, "Melnyk", 1, 3));
        }

        TEST_METHOD(BinSearch_FindsSecond)
        {
            Student s[5] = {
                MakeStudent("Melnyk", 1, 3),
                MakeStudent("Boyko", 1, 5),
                MakeStudent("Ivanov", 2, 3),
                MakeStudent("Shevchuk", 2, 4),
                MakeStudent("Koval", 2, 4)
            };
            Assert::AreEqual(1, BinSearch(s, 5, "Boyko", 1, 5));
        }

        TEST_METHOD(BinSearch_FindsMiddle)
        {
            Student s[5] = {
                MakeStudent("Melnyk", 1, 3),
                MakeStudent("Boyko", 1, 5),
                MakeStudent("Ivanov", 2, 3),
                MakeStudent("Shevchuk", 2, 4),
                MakeStudent("Koval", 2, 4)
            };
            Assert::AreEqual(2, BinSearch(s, 5, "Ivanov", 2, 3));
        }

        TEST_METHOD(BinSearch_FindsFourth)
        {
            Student s[5] = {
                MakeStudent("Melnyk", 1, 3),
                MakeStudent("Boyko", 1, 5),
                MakeStudent("Ivanov", 2, 3),
                MakeStudent("Shevchuk", 2, 4),
                MakeStudent("Koval", 2, 4)
            };
            Assert::AreEqual(3, BinSearch(s, 5, "Shevchuk", 2, 4));
        }

        TEST_METHOD(BinSearch_FindsLast)
        {
            Student s[5] = {
                MakeStudent("Melnyk", 1, 3),
                MakeStudent("Boyko", 1, 5),
                MakeStudent("Ivanov", 2, 3),
                MakeStudent("Shevchuk", 2, 4),
                MakeStudent("Koval", 2, 4)
            };
            Assert::AreEqual(4, BinSearch(s, 5, "Koval", 2, 4));
        }

        TEST_METHOD(BinSearch_WrongKurs_NotFound)
        {
            Student s[5] = {
                MakeStudent("Melnyk", 1, 3),
                MakeStudent("Boyko", 1, 5),
                MakeStudent("Ivanov", 2, 3),
                MakeStudent("Shevchuk", 2, 4),
                MakeStudent("Koval", 2, 4)
            };
            Assert::AreEqual(-1, BinSearch(s, 5, "Koval", 1, 4));
        }

        TEST_METHOD(BinSearch_WrongMark_NotFound)
        {
            Student s[5] = {
                MakeStudent("Melnyk", 1, 3),
                MakeStudent("Boyko", 1, 5),
                MakeStudent("Ivanov", 2, 3),
                MakeStudent("Shevchuk", 2, 4),
                MakeStudent("Koval", 2, 4)
            };
            Assert::AreEqual(-1, BinSearch(s, 5, "Koval", 2, 3));
        }

        TEST_METHOD(BinSearch_WrongSurname_NotFound)
        {
            Student s[5] = {
                MakeStudent("Melnyk", 1, 3),
                MakeStudent("Boyko", 1, 5),
                MakeStudent("Ivanov", 2, 3),
                MakeStudent("Shevchuk", 2, 4),
                MakeStudent("Koval", 2, 4)
            };
            Assert::AreEqual(-1, BinSearch(s, 5, "Zhuk", 2, 4));
        }

        TEST_METHOD(BinSearch_EmptyArray_NotFound)
        {
            Student* s = nullptr;
            Assert::AreEqual(-1, BinSearch(s, 0, "Koval", 2, 4));
        }

        TEST_METHOD(SortThenBinSearch_FindsEveryStudent)
        {
            Student s[5] = {
                MakeStudent("Koval", 2, 4),
                MakeStudent("Boyko", 1, 5),
                MakeStudent("Shevchuk", 2, 4),
                MakeStudent("Melnyk", 1, 3),
                MakeStudent("Ivanov", 2, 3)
            };
            Sort(s, 5);
            Assert::AreEqual(3, BinSearch(s, 5, "Shevchuk", 2, 4));
            Assert::AreEqual(4, BinSearch(s, 5, "Koval", 2, 4));
            Assert::AreEqual(0, BinSearch(s, 5, "Melnyk", 1, 3));
            Assert::AreEqual(-1, BinSearch(s, 5, "Melnyk", 2, 3));
        }

        TEST_METHOD(ThirdMark_IsInformatics)
        {
            Student st = MakeStudent("A", 1, 4);
            Assert::AreEqual(4, ThirdMark(st));
        }

    };
}