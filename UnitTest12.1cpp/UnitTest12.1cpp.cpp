#include "pch.h"
#include "CppUnitTest.h"
#include <fstream>
#include <cstdio>

#define UNIT_TEST
#include "../LABA-12.1cpp/LABA-12.1cpp.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest121cpp
{
    TEST_CLASS(UnitTest121cpp)
    {
    public:
        TEST_METHOD(TestProcessBIN_MixedNumbers)
        {
            const char* inFile = "test_in_12_1.dat";
            const char* outFile = "test_out_12_1.dat";

            int arr[] = { 12, -7, 4, 19, 8, -3, 25, 6 };
            std::ofstream fout(inFile, std::ios::binary);
            Assert::IsTrue(fout.is_open());
            for (int v : arr)
                fout.write((char*)&v, sizeof(v));
            fout.close();

            ProcessBIN(inFile, outFile);

            std::ifstream fin(outFile, std::ios::binary);
            Assert::IsTrue(fin.is_open());
            int res1 = 0, res2 = 0;
            Assert::IsTrue((bool)fin.read((char*)&res1, sizeof(res1)));
            Assert::IsTrue((bool)fin.read((char*)&res2, sizeof(res2)));
            fin.close();

            std::remove(inFile);
            std::remove(outFile);

            Assert::AreEqual(25, res1);
            Assert::AreEqual(4, res2);
        }

        TEST_METHOD(TestProcessBIN_NegativeNumbers)
        {
            const char* inFile = "test_neg_in.dat";
            const char* outFile = "test_neg_out.dat";

            int arr[] = { -10, -5, -2, -11 };
            std::ofstream fout(inFile, std::ios::binary);
            Assert::IsTrue(fout.is_open());
            for (int v : arr)
                fout.write((char*)&v, sizeof(v));
            fout.close();

            ProcessBIN(inFile, outFile);

            std::ifstream fin(outFile, std::ios::binary);
            Assert::IsTrue(fin.is_open());
            int res1 = 0, res2 = 0;
            Assert::IsTrue((bool)fin.read((char*)&res1, sizeof(res1)));
            Assert::IsTrue((bool)fin.read((char*)&res2, sizeof(res2)));
            fin.close();

            std::remove(inFile);
            std::remove(outFile);

            Assert::AreEqual(-5, res1);
            Assert::AreEqual(-10, res2);
        }
    };
}
