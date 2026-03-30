#include "pch.h"
#include "CppUnitTest.h"
#include "E:\Документи\навчання\Pr10.x\PR10.4\PR104\PR104\PR104.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTestLab128
{
	TEST_CLASS(UnitTestLab128)
	{
	public:

		TEST_METHOD(TestConvertToUAH)
		{
			double priceUSD = 100.0;
			double rate = 45.0;

			double result = ConvertToUAH(priceUSD, rate);

			Assert::AreEqual(4500.0, result, 0.0001);
		}
	};
}