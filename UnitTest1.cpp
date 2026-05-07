#include "pch.h"
#include "CppUnitTest.h"
#include <stdexcept>
#define UNIT_TEST
#include "../lab6.4.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
    TEST_CLASS(UnitTest1)
    {
    public:

        TEST_METHOD(IntArray_IndexingAndSize)
        {
            ParamArray<int> a(3);
            a[0] = 10;
            a[1] = 20;
            a[2] = 30;

            Assert::AreEqual((size_t)3, a.size());
            Assert::AreEqual(10, a[0]);
            Assert::AreEqual(20, a[1]);
            Assert::AreEqual(30, a[2]);
        }

        TEST_METHOD(CopyAssignment_DeepCopy)
        {
            ParamArray<int> a(2);
            a[0] = 1;
            a[1] = 2;

            ParamArray<int> b;
            b = a;          // copy assignment
            a[0] = 100;     // change source

            Assert::AreEqual(1, b[0]);  // b must stay unchanged
            Assert::AreEqual(2, b[1]);
        }

        TEST_METHOD(ComparisonOperators_WorkCorrectly)
        {
            ParamArray<int> a(3), b(3), c(3), d(2);

            a[0] = 1; a[1] = 2; a[2] = 3;
            b[0] = 1; b[1] = 2; b[2] = 3;
            c[0] = 1; c[1] = 2; c[2] = 4;
            d[0] = 1; d[1] = 2;

            Assert::IsTrue(a == b);
            Assert::IsTrue(a != c);
            Assert::IsTrue(a < c);
            Assert::IsTrue(c > a);
            Assert::IsTrue(d < a); // prefix is smaller
            Assert::IsTrue(a >= b);
            Assert::IsTrue(a <= b);
        }

        TEST_METHOD(IndexOutOfRange_ThrowsException)
        {
            ParamArray<int> a(2);
            bool thrown = false;

            try
            {
                (void)a[2];
            }
            catch (const std::out_of_range&)
            {
                thrown = true;
            }

            Assert::IsTrue(thrown);
        }

        TEST_METHOD(DoubleInstantiation_Works)
        {
            ParamArray<double> x(2);
            x[0] = 1.25;
            x[1] = 2.50;

            Assert::AreEqual(1.25, x[0], 0.000001);
            Assert::AreEqual(2.50, x[1], 0.000001);
        }
    };
}