#include "pch.h"
#include "CppUnitTest.h"
#include "task.h"
#include "../lab10.3/find.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;


namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:

		TEST_METHOD(Test_EvenSumGreater)
		{
			int A[] = { 10, 1, 5, 1 };
			Assert::IsTrue(compareSums(A, 4));
		}

		TEST_METHOD(Test_OddSumGreater)
		{
			int A[] = { 1, 10, 1, 10 };
			Assert::IsFalse(compareSums(A, 4));
		}

		TEST_METHOD(Test_EqualSums)
		{
			int A[] = { 5, 5, 5, 5 };
			Assert::IsFalse(compareSums(A, 4));
		}

		TEST_METHOD(Test_SingleElement)
		{
			int A[] = { 100 };
			Assert::IsTrue(compareSums(A, 1));
		}

		TEST_METHOD(Test_NegativeNumbers)
		{
			int A[] = { -2, -1, -3, -4 };
			int result = findLargerSum(A, 4);
			Assert::AreEqual(-5, result); 
		}
	};
}