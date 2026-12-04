#include "CppUnitTest.h"
#include <sstream>
#include <stdexcept>
#include "../include/Matrix.h"
#include "../include/ConstantGenerator.h"
#include "../include/ZeroGenerator.h"
#include "../include/IStreamGenerator.h"
#include "../include/RandomGenerator.h"
#include "../include/Task1.h"
#include "../include/Task2.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace miit::algebra;

namespace UnitTests
{
	TEST_CLASS(ConstantGeneratorTests)
	{
	public:
		TEST_METHOD(ReturnsConstant)
		{
			ConstantGenerator gen(25);
			Assert::AreEqual(25, gen.generate());
			Assert::AreEqual(25, gen.generate());
		}

		TEST_METHOD(ReturnsNegativeConstant)
		{
			ConstantGenerator gen(-10);
			Assert::AreEqual(-10, gen.generate());
		}
	};

	TEST_CLASS(ZeroGeneratorTests)
	{
	public:
		TEST_METHOD(ReturnsZero)
		{
			ZeroGenerator gen;
			Assert::AreEqual(0, gen.generate());
		}
	};

	TEST_CLASS(IStreamGeneratorTests)
	{
	public:
		TEST_METHOD(ReadsFromStream)
		{
			std::istringstream input("5 -8 14");
			IStreamGenerator gen(input);

			Assert::AreEqual(5, gen.generate());
			Assert::AreEqual(-8, gen.generate());
			Assert::AreEqual(14, gen.generate());
		}
	};

	TEST_CLASS(RandomGeneratorTests)
	{
	public:
		TEST_METHOD(GeneratesInRange)
		{
			RandomGenerator gen(1, 10);
			for (int i = 0; i < 30; i++)
			{
				int val = gen.generate();
				Assert::IsTrue(val >= 1 && val <= 10);
			}
		}

		TEST_METHOD(ThrowsWhenMinGreaterThanMax)
		{
			Assert::ExpectException<std::invalid_argument>([]() {
				RandomGenerator(15, 2);
			});
		}
	};

	TEST_CLASS(MatrixTests)
	{
	public:
		TEST_METHOD(DefaultConstructorIsEmpty)
		{
			Matrix<int> m;
			Assert::AreEqual(static_cast<size_t>(0), m.rowsCount());
			Assert::AreEqual(static_cast<size_t>(0), m.columnsCount());
		}

		TEST_METHOD(ConstructorCreatesZeroMatrix)
		{
			Matrix<int> m(2, 3);
			Assert::AreEqual(static_cast<size_t>(2), m.rowsCount());
			Assert::AreEqual(static_cast<size_t>(3), m.columnsCount());
			Assert::AreEqual(0, m[0][0]);
			Assert::AreEqual(0, m[1][2]);
		}

		TEST_METHOD(ConstructorThrowsOnInvalidSize)
		{
			Assert::ExpectException<std::invalid_argument>([]() {
				Matrix<int>(0, 2);
			});
			Assert::ExpectException<std::invalid_argument>([]() {
				Matrix<int>(2, 0);
			});
		}

		TEST_METHOD(CopyConstructorWorks)
		{
			Matrix<int> a(2, 2);
			a[0][0] = 5;
			a[0][1] = 6;

			Matrix<int> b(a);
			b[0][0] = 99;

			Assert::AreEqual(5, a[0][0]);
			Assert::AreEqual(99, b[0][0]);
			Assert::AreEqual(6, b[0][1]);
		}

		TEST_METHOD(AssignmentOperatorWorks)
		{
			Matrix<int> a(1, 2);
			a[0][0] = 3;
			a[0][1] = 7;

			Matrix<int> b;
			b = a;

			Assert::AreEqual(3, b[0][0]);
			Assert::AreEqual(7, b[0][1]);
		}

		TEST_METHOD(EqualityOperators)
		{
			Matrix<int> a(2, 2);
			Matrix<int> b(2, 2);
			a[0][0] = 1;
			b[0][0] = 1;

			Assert::IsTrue(a == b);
			Assert::IsFalse(a != b);

			b[0][1] = 2;
			Assert::IsTrue(a != b);
		}

		TEST_METHOD(IndexOperatorThrowsOutOfRange)
		{
			Matrix<int> m(2, 2);
			Assert::ExpectException<std::out_of_range>([&]() {
				(void)m[2][0];
			});
			Assert::ExpectException<std::out_of_range>([&]() {
				(void)m[5][0];
			});
		}

		TEST_METHOD(FillWithGenerator)
		{
			Matrix<int> m(2, 2);
			ConstantGenerator gen(7);
			m.fill(gen);

			Assert::AreEqual(7, m[0][0]);
			Assert::AreEqual(7, m[0][1]);
			Assert::AreEqual(7, m[1][0]);
			Assert::AreEqual(7, m[1][1]);
		}

		TEST_METHOD(ToStringAndOutputOperator)
		{
			Matrix<int> m(2, 2);
			m[0][0] = 1; m[0][1] = 2;
			m[1][0] = 3; m[1][1] = 4;

			std::string expected = "1\t2\n3\t4\n";
			Assert::AreEqual(expected.c_str(), m.toString().c_str());

			std::ostringstream ss;
			ss << m;
			Assert::AreEqual(expected.c_str(), ss.str().c_str());
		}

		TEST_METHOD(InputOperator)
		{
			Matrix<int> m(1, 2);
			std::istringstream ss("10 20");
			ss >> m;

			Assert::AreEqual(10, m[0][0]);
			Assert::AreEqual(20, m[0][1]);
		}

		TEST_METHOD(TemplateWorksWithDouble)
		{
			Matrix<double> md(2, 2);
			md[0][0] = 1.5;
			md[0][1] = -4.2;
			md[1][0] = 3.1;
			md[1][1] = 2.0;

			Assert::AreEqual(static_cast<size_t>(2), md.rowsCount());
			Assert::AreEqual(static_cast<size_t>(2), md.columnsCount());
			Assert::AreEqual(-4.2, md[0][1]);
		}

		TEST_METHOD(ConstMatrixMethodsWork)
		{
			Matrix<int> m(2, 2);
			m[0][0] = -12; m[0][1] = 5;
			m[1][0] = 7;   m[1][1] = 0;

			const Matrix<int>& constRef = m;
			Assert::AreEqual(static_cast<size_t>(2), constRef.rowsCount());
			Assert::AreEqual(static_cast<size_t>(2), constRef.columnsCount());
			Assert::AreEqual(-12, constRef[0][0]);
			Assert::AreEqual(0, constRef[1][1]);
			std::string expected = "-12\t5\n7\t0\n";
			Assert::AreEqual(expected.c_str(), constRef.toString().c_str());
		}
	};

	TEST_CLASS(Task1Tests)
	{
	public:
		TEST_METHOD(ReplacesZeroWithMaxAbs)
		{
			std::istringstream input("0 10 30 5 0 2");
			IStreamGenerator gen(input);
			Matrix<int> m(2, 3);

			Task1 task(m, gen);
			Matrix<int> res = task.solve();

			Assert::AreEqual(30, res[0][0]);
			Assert::AreEqual(10, res[0][1]);
			Assert::AreEqual(30, res[0][2]);
			Assert::AreEqual(5,  res[1][0]);
			Assert::AreEqual(30, res[1][1]);
			Assert::AreEqual(2,  res[1][2]);
		}

		TEST_METHOD(ReplacesZeroWithNegativeMaxAbs)
		{
			std::istringstream input("-40 0 0 15");
			IStreamGenerator gen(input);
			Matrix<int> m(2, 2);

			Task1 task(m, gen);
			Matrix<int> res = task.solve();

			Assert::AreEqual(-40, res[0][0]);
			Assert::AreEqual(-40, res[0][1]);
			Assert::AreEqual(-40, res[1][0]);
			Assert::AreEqual(15,  res[1][1]);
		}

		TEST_METHOD(NoZeroesMatrixUnchanged)
		{
			std::istringstream input("1 2 3 4");
			IStreamGenerator gen(input);
			Matrix<int> m(2, 2);

			Task1 task(m, gen);
			Matrix<int> res = task.solve();

			Assert::AreEqual(1, res[0][0]);
			Assert::AreEqual(2, res[0][1]);
			Assert::AreEqual(3, res[1][0]);
			Assert::AreEqual(4, res[1][1]);
		}

		TEST_METHOD(EntireColumnOfZeroes)
		{
			std::istringstream input("0 8 0 2 0 3");
			IStreamGenerator gen(input);
			Matrix<int> m(3, 2);

			Task1 task(m, gen);
			Matrix<int> res = task.solve();

			Assert::AreEqual(8, res[0][0]);
			Assert::AreEqual(8, res[1][0]);
			Assert::AreEqual(8, res[2][0]);
			Assert::AreEqual(8, res[0][1]);
		}
	};

	TEST_CLASS(Task2Tests)
	{
	public:
		TEST_METHOD(InsertsZeroColumnAfterColumnsWithMaxAbs)
		{
			std::istringstream input("20 5 20 1 7 3");
			IStreamGenerator gen(input);
			Matrix<int> m(2, 3);

			Task2 task(m, gen);
			Matrix<int> res = task.solve();

			Assert::AreEqual(static_cast<size_t>(5), res.columnsCount());

			Assert::AreEqual(20, res[0][0]);
			Assert::AreEqual(1,  res[1][0]);
			Assert::AreEqual(0,  res[0][1]);
			Assert::AreEqual(0,  res[1][1]);
			Assert::AreEqual(5,  res[0][2]);
			Assert::AreEqual(7,  res[1][2]);
			Assert::AreEqual(20, res[0][3]);
			Assert::AreEqual(3,  res[1][3]);
			Assert::AreEqual(0,  res[0][4]);
			Assert::AreEqual(0,  res[1][4]);
		}

		TEST_METHOD(InsertsZeroColumnForNegativeMaxAbs)
		{
			std::istringstream input("-30 30 5 2 1 4");
			IStreamGenerator gen(input);
			Matrix<int> m(2, 3);

			Task2 task(m, gen);
			Matrix<int> res = task.solve();

			Assert::AreEqual(static_cast<size_t>(5), res.columnsCount());

			Assert::AreEqual(-30, res[0][0]);
			Assert::AreEqual(2,   res[1][0]);
			Assert::AreEqual(0,   res[0][1]);
			Assert::AreEqual(0,   res[1][1]);
			Assert::AreEqual(30,  res[0][2]);
			Assert::AreEqual(1,   res[1][2]);
			Assert::AreEqual(0,   res[0][3]);
			Assert::AreEqual(0,   res[1][3]);
			Assert::AreEqual(5,   res[0][4]);
			Assert::AreEqual(4,   res[1][4]);
		}

		TEST_METHOD(EmptyMatrix)
		{
			ZeroGenerator gen;
			Matrix<int> m;
			Task2 task(m, gen);
			Matrix<int> res = task.solve();

			Assert::AreEqual(static_cast<size_t>(0), res.rowsCount());
			Assert::AreEqual(static_cast<size_t>(0), res.columnsCount());
		}
	};
}
