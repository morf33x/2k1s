#include "CppUnitTest.h"
#include <chrono>
#include <stdexcept>
#include <string>
#include <vector>
#include "../Project22/Vegetable.h"
#include "../Project22/WeightVegetable.h"
#include "../Project22/PackagedVegetable.h"
#include "../Project22/GreensVegetable.h"
#include "../Project22/StockOperation.h"
#include "../Project22/VegetableShop.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using std::chrono::year;

namespace UnitTests
{
    TEST_CLASS(VegetableHierarchyTests)
    {
    public:
        TEST_METHOD(PolymorphicPropertiesWork)
        {
            WeightVegetable potato("Картофель", 30.0, 50.0, 100.0, 10.0, year{ 2026 } / 12 / 1, 25.0, "Гала");
            PackagedVegetable tomato("Томаты", 100.0, 160.0, 20.0, 2.0, year{ 2026 } / 12 / 2, "лоток", 5);
            GreensVegetable dill("Укроп", 20.0, 45.0, 30.0, 3.0, year{ 2026 } / 12 / 3, 100, true);

            std::vector<const Vegetable*> items = { &potato, &tomato, &dill };

            Assert::AreEqual(std::string("Весовой овощ"), items[0]->getCategory());
            Assert::AreEqual(std::string("Фасованный овощ"), items[1]->getCategory());
            Assert::AreEqual(std::string("Свежая зелень"), items[2]->getCategory());

            Assert::AreEqual(90.0, items[0]->getGoodPercentage(), 0.001);
            Assert::AreEqual(10.0, items[0]->getSpoiledPercentage(), 0.001);
        }

        TEST_METHOD(MarkSpoiledAndSellUpdateQuantities)
        {
            WeightVegetable onion("Лук", 20.0, 35.0, 50.0, 5.0, year{ 2026 } / 12 / 1, 10.0, "Репчатый");
            onion.sell(20.0);
            onion.markSpoiled(5.0);

            Assert::AreEqual(10.0, onion.getSpoiledQuantity(), 0.001);
            Assert::AreEqual(20.0, onion.getSoldQuantity(), 0.001);
            Assert::AreEqual(40.0, onion.getGoodQuantity(), 0.001);
            Assert::AreEqual(20.0, onion.getAvailableQuantity(), 0.001);
        }

        TEST_METHOD(InvalidVegetableArgumentsThrow)
        {
            Assert::ExpectException<std::invalid_argument>([]() {
                WeightVegetable("", 10.0, 20.0, 10.0, 0.0, year{ 2026 } / 12 / 1, 5.0, "Сорт");
                });
            Assert::ExpectException<std::invalid_argument>([]() {
                PackagedVegetable("Огурцы", 10.0, 20.0, 10.0, 15.0, year{ 2026 } / 12 / 1, "лоток", 5);
                });
            Assert::ExpectException<std::invalid_argument>([]() {
                GreensVegetable("Петрушка", 10.0, 20.0, 10.0, 0.0, year{ 2026 } / 12 / 1, 0, true);
                });
            Assert::ExpectException<std::invalid_argument>([]() {
                WeightVegetable("Картофель", 10.0, 20.0, 10.0, 0.0, year{ 2026 } / 2 / 29, 5.0, "Гала");
                });
        }
    };

    TEST_CLASS(VegetableShopTests)
    {
    public:
        TEST_METHOD(Task1_AssortmentOnDate)
        {
            WeightVegetable potato("Картофель", 30.0, 50.0, 100.0, 0.0, year{ 2026 } / 12 / 1, 25.0, "Гала");
            GreensVegetable dill("Укроп", 20.0, 40.0, 20.0, 0.0, year{ 2026 } / 12 / 5, 100, true);

            VegetableShop shop;
            shop.addProduct(potato);
            shop.addProduct(dill);

            const auto onDec3 = shop.getAssortmentOnDate(year{ 2026 } / 12 / 3);
            Assert::AreEqual(static_cast<size_t>(1), onDec3.size());
            Assert::AreEqual(std::string("Картофель"), onDec3[0]->getName());

            const auto onDec5 = shop.getAssortmentOnDate(year{ 2026 } / 12 / 5);
            Assert::AreEqual(static_cast<size_t>(2), onDec5.size());
        }

        TEST_METHOD(Task2_ProductFlowIncomingAndOutgoing)
        {
            WeightVegetable potato("Картофель", 30.0, 55.0, 100.0, 10.0, year{ 2026 } / 12 / 1, 25.0, "Гала");

            VegetableShop shop;
            shop.addProduct(potato);
            shop.sellProduct("Картофель", 30.0, year{ 2026 } / 12 / 2);
            shop.sellProduct("Картофель", 15.0, year{ 2026 } / 12 / 4);

            const auto flow = shop.getProductFlow("Картофель");
            Assert::AreEqual(static_cast<size_t>(3), flow.size());
            Assert::AreEqual(100.0, shop.getTotalIncoming("Картофель"), 0.001);
            Assert::AreEqual(45.0, shop.getTotalOutgoing("Картофель"), 0.001);
        }

        TEST_METHOD(Task3_CalculateProfitInPeriod)
        {
            PackagedVegetable tomato("Томаты", 100.0, 160.0, 50.0, 0.0, year{ 2026 } / 12 / 1, "лоток", 7);

            VegetableShop shop;
            shop.addProduct(tomato);
            shop.sellProduct("Томаты", 10.0, year{ 2026 } / 12 / 2);  // прибыль 600
            shop.sellProduct("Томаты", 5.0, year{ 2026 } / 12 / 10);  // прибыль 300
            shop.sellProduct("Томаты", 20.0, year{ 2026 } / 12 / 20); // вне периода
const double profit = shop.calculateProfit("Томаты", year{ 2026 } / 12 / 1, year{ 2026 } / 12 / 15);
Assert::AreEqual(900.0, profit, 0.001);
  }

  TEST_METHOD(Task4_QualityRatioAcrossBatches)
  {
      WeightVegetable batch1("Картофель", 30.0, 50.0, 100.0, 20.0, year{ 2026 } / 12 / 1, 25.0, "Гала");
      WeightVegetable batch2("Картофель", 32.0, 52.0, 100.0, 0.0, year{ 2026 } / 12 / 3, 25.0, "Ред Скарлет");

      VegetableShop shop;
      shop.addProduct(batch1);
      shop.addProduct(batch2);

      // Всего 200 кг, испорчено 20 кг -> 90% хорошего, 10% испорченного
      const auto ratio = shop.getQualityRatio("Картофель");
      Assert::AreEqual(90.0, ratio.first, 0.001);
      Assert::AreEqual(10.0, ratio.second, 0.001);
  }

  TEST_METHOD(Task5_SoldQuantityInPeriod)
  {
      GreensVegetable dill("Укроп", 20.0, 45.0, 50.0, 0.0, year{ 2026 } / 12 / 1, 100, true);

      VegetableShop shop;
      shop.addProduct(dill);
      shop.sellProduct("Укроп", 10.0, year{ 2026 } / 12 / 2);
      shop.sellProduct("Укроп", 12.0, year{ 2026 } / 12 / 5);
      shop.sellProduct("Укроп", 8.0, year{ 2026 } / 12 / 15);

      const double sold = shop.getSoldQuantity("Укроп", year{ 2026 } / 12 / 1, year{ 2026 } / 12 / 10);
      Assert::AreEqual(22.0, sold, 0.001);
  }

  TEST_METHOD(InvalidOperationsThrow)
  {
      WeightVegetable potato("Картофель", 30.0, 50.0, 20.0, 5.0, year{ 2026 } / 12 / 5, 10.0, "Гала");
      VegetableShop shop;
      shop.addProduct(potato);

      // Продажа до даты поступления
      Assert::ExpectException<std::invalid_argument>([&]() {
          shop.sellProduct("Картофель", 5.0, year{ 2026 } / 12 / 4);
          });

      // Продажа больше доступного (доступно 15 кг)
      Assert::ExpectException<std::invalid_argument>([&]() {
          shop.sellProduct("Картофель", 16.0, year{ 2026 } / 12 / 6);
          });

      // Некорректная дата
      Assert::ExpectException<std::invalid_argument>([&]() {
          (void)shop.getAssortmentOnDate(year{ 2026 } / 2 / 30);
          });

      // Некорректный период
      Assert::ExpectException<std::invalid_argument>([&]() {
          (void)shop.calculateProfit("Картофель", year{ 2026 } / 12 / 10, year{ 2026 } / 12 / 1);
          });

      // Несуществующий товар для соотношения качества
      Assert::ExpectException<std::invalid_argument>([&]() {
          (void)shop.getQualityRatio("Баклажаны");
          });
  }
 };
}