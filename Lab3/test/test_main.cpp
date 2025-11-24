#include <gtest/gtest.h>
#include "../src/main.hpp"

// Тести для функції validateInput
// Тест 1 Провірка коректних вхідних данних
TEST(ValidationTest, ValidInput_ReturnsTrue) {
    EXPECT_TRUE(validateInput(1.0, 5.0, 1.0, 3)); //нормальний випадок
    EXPECT_TRUE(validateInput(0.0, 10.0, 0.5, 5));  //нульове а, дрібний крок
    EXPECT_TRUE(validateInput(-5.0, 5.0, 0.1, 10));  //відʼємне а, малий крок
}

// Тест 2 Перевірка некоректних меж a та b (a > b)
TEST(ValidationTest, InvalidAandB_ReturnsFalse) {
    // a = 10, b = 5 - неправильні межі
    EXPECT_FALSE(validateInput(10.0, 5.0, 1.0, 3));
}

// Тест 3 Перевірка некоректного кроку h
TEST(ValidationTest, InvalidH_ReturnsFalse) {
    EXPECT_FALSE(validateInput(1.0, 5.0, 0.0, 3));  // h = 0 - нульовий крок
    EXPECT_FALSE(validateInput(1.0, 5.0, -1.0, 3));  // h = -1 - від'ємний крок
}

// Тест 4 Перевірка некоректного значення n
TEST(ValidationTest, InvalidN_ReturnsFalse) {
    EXPECT_FALSE(validateInput(1.0, 5.0, 1.0, 1));  // n = 1 - замале значення
    EXPECT_FALSE(validateInput(1.0, 5.0, 1.0, 0));  // n = 0 - нульове значення
}

// Тести для функції calculateY
// Тест 5 Обчислення для додатного x (нормальний випадок)
TEST(CalculationTest, PositiveX_NormalCase) {
    // x = 1.0, n = 5: ∑(i-1)² для i=1 до 3 = 0 + 1 + 4 = 5
    EXPECT_DOUBLE_EQ(calculateY(1.0, 5), 5.0);
}

// Тест 6 Обчислення для нульового x
TEST(CalculationTest, PositiveX_ZeroCase) {
     // x = 0.0, n = 4: ∑(i-0)² для i=1 до 2 = 1 + 4 = 5
    EXPECT_DOUBLE_EQ(calculateY(0.0, 4), 5.0);
}

// Тест 7 Обчислення для граничного n
TEST(CalculationTest, PositiveX_BoundaryN) {
      // x = 2.0, n = 3: тільки i=1: (1-2)² = 1
    EXPECT_DOUBLE_EQ(calculateY(2.0, 3), 1.0);
}

// Тест 8 Обчислення для мінімального n
TEST(CalculationTest, PositiveX_MinimalN) {
     // x = 1.0, n = 2: немає елементів для суми (i від 1 до 0)
    EXPECT_DOUBLE_EQ(calculateY(1.0, 2), 0.0);
}

// Тест 9 Обчислення для від'ємного x
TEST(CalculationTest, NegativeX_SmallN) {
    // x = -1.0, n = 3: ∑∏(i-j) для i=0 до 3, j=i до 2
    double result = calculateY(-1.0, 3);

    // Обчислюємо очікуване значення вручну для перевірки
    double expected = 0.0;
    for (int i = 0; i <= 3; i++) {
        double product = 1.0;
        for (int j = i; j <= 2; j++) {
            product *= (i - j);
        }
        expected += product;
    }
    EXPECT_DOUBLE_EQ(result, expected);
}

// Тест 10 Обчислення для граничних випадків
TEST(CalculationTest, BoundaryCases) {
    EXPECT_DOUBLE_EQ(calculateY(0.0, 5), 14.0); // x = 0, n = 5: ∑(i)² для i=1 до 3 = 1 + 4 + 9 = 14
    EXPECT_DOUBLE_EQ(calculateY(0.0, 6), 30.0);  // x = 0, n = 6: ∑(i)² для i=1 до 4 = 1 + 4 + 9 + 16 = 30
}
