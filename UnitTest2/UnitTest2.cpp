#include "pch.h"
#include "CppUnitTest.h"
#include "../6.6oop/Stack.hpp" 

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest2
{
	TEST_CLASS(UnitTest2)
	{
	public:

		TEST_METHOD(TestPushAndSize)
		{
			Stack<int> s(5);

			s.push(10);
			s.push(20);

			Assert::AreEqual((size_t)2, s.size(), L"Розмір стеку після двох push має бути 2");
			Assert::AreEqual(20, s.top(), L"Верхній елемент має бути 20");
		}

		TEST_METHOD(TestPushWithAutoResize)
		{
			Stack<int> s(2);

			s.push(1);
			s.push(2);
			s.push(3); 

			Assert::AreEqual((size_t)3, s.size());
			Assert::IsTrue(s.capacity() > 2, L"Capacity має збільшитися після переповнення");
			Assert::AreEqual(3, s.top());
		}

		TEST_METHOD(TestPopException)
		{
			Stack<int> s(5);

			auto func = [&s] { s.pop(); };
			Assert::ExpectException<std::out_of_range>(func, L"Порожній стек мав викинути виняток при pop()");
		}
	};
}