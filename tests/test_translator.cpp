#include <gtest/gtest.h>
#include "translator.h"

// токены
TEST(TranslatorTokenize, SimpleExpression) {
    Translator t;
    vector<Token> tokens = t.tokenize("1+2");
    ASSERT_EQ(tokens.size(), 3u);
    EXPECT_EQ(tokens[0].type, NUMBER);
    EXPECT_EQ(tokens[0].value, 1);
    EXPECT_EQ(tokens[1].type, OPERATOR);
    EXPECT_EQ(tokens[1].text, "+");
    EXPECT_EQ(tokens[2].type, NUMBER);
    EXPECT_EQ(tokens[2].value, 2);
}

TEST(TranslatorTokenize, SpacesAreIgnored) {
    Translator t;
    vector<Token> tokens = t.tokenize("  1   +  2  ");
    EXPECT_EQ(tokens.size(), 3u);
}

TEST(TranslatorTokenize, DecimalNumber) {
    Translator t;
    vector<Token> tokens = t.tokenize("3.25");
    ASSERT_EQ(tokens.size(), 1u);
    EXPECT_DOUBLE_EQ(tokens[0].value, 3.25);
}

TEST(TranslatorTokenize, Brackets) {
    Translator t;
    vector<Token> tokens = t.tokenize("(1)");
    ASSERT_EQ(tokens.size(), 3u);
    EXPECT_EQ(tokens[0].type, LEFT_BRACKET);
    EXPECT_EQ(tokens[2].type, RIGHT_BRACKET);
}

TEST(TranslatorTokenize, Function) {
    Translator t;
    vector<Token> tokens = t.tokenize("sin(0)");
    ASSERT_EQ(tokens.size(), 4u);
    EXPECT_EQ(tokens[0].type, FUNCTION);
    EXPECT_EQ(tokens[0].text, "sin");
}

TEST(TranslatorTokenize, UnaryMinusAtStart) {
    Translator t;
    vector<Token> tokens = t.tokenize("-5");
    ASSERT_EQ(tokens.size(), 2u);
    EXPECT_EQ(tokens[0].text, "u-");
}

TEST(TranslatorTokenize, BinaryMinus) {
    Translator t;
    vector<Token> tokens = t.tokenize("5-3");
    EXPECT_EQ(tokens[1].text, "-");
}

TEST(TranslatorTokenize, UnaryMinusAfterOperatorAndBracket) {
    Translator t;
    vector<Token> a = t.tokenize("2*-3");
    EXPECT_EQ(a[2].text, "u-");
    vector<Token> b = t.tokenize("(-3)");
    EXPECT_EQ(b[1].text, "u-");
}

TEST(TranslatorTokenize, Constants) {
    Translator t;
    vector<Token> tokens = t.tokenize("pi");
    ASSERT_EQ(tokens.size(), 1u);
    EXPECT_EQ(tokens[0].type, NUMBER);
    EXPECT_NEAR(tokens[0].value, 3.14159265, 1e-8);
}

// польская запись
TEST(TranslatorPostfix, Priority) {
    Translator t;
    EXPECT_EQ(t.postfix_to_string(t.to_postfix(t.tokenize("3+4*2"))), "3 4 2 * +");
}

TEST(TranslatorPostfix, Brackets) {
    Translator t;
    EXPECT_EQ(t.postfix_to_string(t.to_postfix(t.tokenize("(1+2)*3"))), "1 2 + 3 *");
}

TEST(TranslatorPostfix, LeftAssociativity) {
    Translator t;
    EXPECT_EQ(t.postfix_to_string(t.to_postfix(t.tokenize("1-2-3"))), "1 2 - 3 -");
}

TEST(TranslatorPostfix, PowerIsRightAssociative) {
    Translator t;
    EXPECT_EQ(t.postfix_to_string(t.to_postfix(t.tokenize("2^3^2"))), "2 3 2 ^ ^");
}

TEST(TranslatorPostfix, UnaryMinus) {
    Translator t;
    EXPECT_EQ(t.postfix_to_string(t.to_postfix(t.tokenize("-5+3"))), "5 u- 3 +");
}

TEST(TranslatorPostfix, UnaryMinusAfterPower) {
    Translator t;
    EXPECT_EQ(t.postfix_to_string(t.to_postfix(t.tokenize("2^-3"))), "2 3 u- ^");
}

TEST(TranslatorPostfix, Function) {
    Translator t;
    EXPECT_EQ(t.postfix_to_string(t.to_postfix(t.tokenize("sin(1+2)"))), "1 2 + sin");
}

TEST(TranslatorPostfix, NestedFunctions) {
    Translator t;
    EXPECT_EQ(t.postfix_to_string(t.to_postfix(t.tokenize("sin(cos(0))"))), "0 cos sin");
}

// вычисления
TEST(TranslatorCalc, SingleNumber) {
    Translator t;
    EXPECT_DOUBLE_EQ(t.evaluate("42"), 42);
}

TEST(TranslatorCalc, FourOperations) {
    Translator t;
    EXPECT_DOUBLE_EQ(t.evaluate("2+3"), 5);
    EXPECT_DOUBLE_EQ(t.evaluate("2-3"), -1);
    EXPECT_DOUBLE_EQ(t.evaluate("2*3"), 6);
    EXPECT_DOUBLE_EQ(t.evaluate("10/4"), 2.5);
}

TEST(TranslatorCalc, PriorityOfOperations) {
    Translator t;
    EXPECT_DOUBLE_EQ(t.evaluate("2+3*4"), 14);
    EXPECT_DOUBLE_EQ(t.evaluate("2*3+4"), 10);
}

TEST(TranslatorCalc, Brackets) {
    Translator t;
    EXPECT_DOUBLE_EQ(t.evaluate("(2+3)*4"), 20);
    EXPECT_DOUBLE_EQ(t.evaluate("2*(3+4)*(5-1)"), 56);
    EXPECT_DOUBLE_EQ(t.evaluate("((((1))))"), 1);
}

TEST(TranslatorCalc, LeftToRight) {
    Translator t;
    EXPECT_DOUBLE_EQ(t.evaluate("10-2-3"), 5);
    EXPECT_DOUBLE_EQ(t.evaluate("100/10/5"), 2);
}

TEST(TranslatorCalc, Power) {
    Translator t;
    EXPECT_DOUBLE_EQ(t.evaluate("2^10"), 1024);
    EXPECT_DOUBLE_EQ(t.evaluate("2^3^2"), 512);
    EXPECT_DOUBLE_EQ(t.evaluate("2^0.5"), std::sqrt(2.0));
    EXPECT_DOUBLE_EQ(t.evaluate("2^-1"), 0.5);
}

TEST(TranslatorCalc, UnaryOperators) {
    Translator t;
    EXPECT_DOUBLE_EQ(t.evaluate("-5"), -5);
    EXPECT_DOUBLE_EQ(t.evaluate("+5"), 5);
    EXPECT_DOUBLE_EQ(t.evaluate("--3"), 3);
    EXPECT_DOUBLE_EQ(t.evaluate("1 - -1"), 2);
    EXPECT_DOUBLE_EQ(t.evaluate("2*-3"), -6);
    EXPECT_DOUBLE_EQ(t.evaluate("-(2+3)"), -5);
}

TEST(TranslatorCalc, UnaryMinusAndPower) {
    Translator t;
    EXPECT_DOUBLE_EQ(t.evaluate("-2^2"), -4);   // как в математике: -(2^2)
    EXPECT_DOUBLE_EQ(t.evaluate("(-2)^2"), 4);
}

TEST(TranslatorCalc, DecimalNumbers) {
    Translator t;
    EXPECT_DOUBLE_EQ(t.evaluate("1.5+2.5"), 4);
    EXPECT_DOUBLE_EQ(t.evaluate(".5+.5"), 1);
    EXPECT_DOUBLE_EQ(t.evaluate("5.+1"), 6);
}

TEST(TranslatorCalc, SpacesAreIgnored) {
    Translator t;
    EXPECT_DOUBLE_EQ(t.evaluate("  2 +   2  "), 4);
}

TEST(TranslatorCalc, SinCosTan) {
    Translator t;
    EXPECT_NEAR(t.evaluate("sin(0)"), 0, 1e-12);
    EXPECT_NEAR(t.evaluate("cos(0)"), 1, 1e-12);
    EXPECT_NEAR(t.evaluate("tan(0)"), 0, 1e-12);
    EXPECT_NEAR(t.evaluate("sin(pi/2)"), 1, 1e-12);
    EXPECT_NEAR(t.evaluate("cos(pi)"), -1, 1e-12);
}

TEST(TranslatorCalc, ExpLnSqrt) {
    Translator t;
    EXPECT_DOUBLE_EQ(t.evaluate("exp(0)"), 1);
    EXPECT_NEAR(t.evaluate("exp(1)"), 2.718281828, 1e-8);
    EXPECT_NEAR(t.evaluate("ln(e)"), 1, 1e-12);
    EXPECT_DOUBLE_EQ(t.evaluate("ln(1)"), 0);
    EXPECT_DOUBLE_EQ(t.evaluate("sqrt(16)"), 4);
    EXPECT_DOUBLE_EQ(t.evaluate("sqrt(0)"), 0);
}

TEST(TranslatorCalc, Constants) {
    Translator t;
    EXPECT_NEAR(t.evaluate("pi"), 3.14159265, 1e-8);
    EXPECT_NEAR(t.evaluate("e"), 2.71828182, 1e-8);
    EXPECT_NEAR(t.evaluate("2*pi"), 6.28318530, 1e-8);
}

TEST(TranslatorCalc, NestedFunctions) {
    Translator t;
    EXPECT_NEAR(t.evaluate("sin(cos(0))"), 0.841470985, 1e-8);
    EXPECT_NEAR(t.evaluate("sqrt(sin(0)^2 + cos(0)^2)"), 1, 1e-12);
}

TEST(TranslatorCalc, FunctionNameInAnyCase) {
    Translator t;
    EXPECT_NEAR(t.evaluate("SIN(0)"), 0, 1e-12);
    EXPECT_NEAR(t.evaluate("Cos(0)"), 1, 1e-12);
}

TEST(TranslatorCalc, ComplexExpression) {
    Translator t;
    EXPECT_DOUBLE_EQ(t.evaluate("(1+2)*(3+4)/7-2^2"), -1);
}

// ошибки
TEST(TranslatorErrors, EmptyExpression) {
    Translator t;
    EXPECT_THROW(t.evaluate(""), runtime_error);
    EXPECT_THROW(t.evaluate("   "), runtime_error);
}

TEST(TranslatorErrors, DivisionByZero) {
    Translator t;
    EXPECT_THROW(t.evaluate("1/0"), runtime_error);
    EXPECT_THROW(t.evaluate("1/(2-2)"), runtime_error);
}

TEST(TranslatorErrors, UnbalancedBrackets) {
    Translator t;
    EXPECT_THROW(t.evaluate("(1+2"), runtime_error);
    EXPECT_THROW(t.evaluate("1+2)"), runtime_error);
    EXPECT_THROW(t.evaluate(")("), runtime_error);
    EXPECT_THROW(t.evaluate("((1+2)"), runtime_error);
}

TEST(TranslatorErrors, EmptyBrackets) {
    Translator t;
    EXPECT_THROW(t.evaluate("()"), runtime_error);
    EXPECT_THROW(t.evaluate("2+()"), runtime_error);
}

TEST(TranslatorErrors, MissingOperand) {
    Translator t;
    EXPECT_THROW(t.evaluate("2+"), runtime_error);
    EXPECT_THROW(t.evaluate("*3"), runtime_error);
    EXPECT_THROW(t.evaluate("2**3"), runtime_error);
    EXPECT_THROW(t.evaluate("2+*3"), runtime_error);
    EXPECT_THROW(t.evaluate("-"), runtime_error);
    EXPECT_THROW(t.evaluate("(2+)"), runtime_error);
}

TEST(TranslatorErrors, MissingOperator) {
    Translator t;
    EXPECT_THROW(t.evaluate("2 3"), runtime_error);
    EXPECT_THROW(t.evaluate("2(3)"), runtime_error);
    EXPECT_THROW(t.evaluate("(2)(3)"), runtime_error);
    EXPECT_THROW(t.evaluate("(2)3"), runtime_error);
    EXPECT_THROW(t.evaluate("2pi"), runtime_error);
}

TEST(TranslatorErrors, BadNumber) {
    Translator t;
    EXPECT_THROW(t.evaluate("1.2.3"), runtime_error);
    EXPECT_THROW(t.evaluate("1..2"), runtime_error);
    EXPECT_THROW(t.evaluate("."), runtime_error);
}

TEST(TranslatorErrors, UnknownSymbol) {
    Translator t;
    EXPECT_THROW(t.evaluate("2$3"), runtime_error);
    EXPECT_THROW(t.evaluate("2+x"), runtime_error);
    EXPECT_THROW(t.evaluate("foo(1)"), runtime_error);
    EXPECT_THROW(t.evaluate("2,5"), runtime_error);
}

TEST(TranslatorErrors, FunctionWithoutBrackets) {
    Translator t;
    EXPECT_THROW(t.evaluate("sin"), runtime_error);
    EXPECT_THROW(t.evaluate("sin 1"), runtime_error);
    EXPECT_THROW(t.evaluate("sin()"), runtime_error);
    EXPECT_THROW(t.evaluate("sin sin(1)"), runtime_error);
}

TEST(TranslatorErrors, FunctionDomain) {
    Translator t;
    EXPECT_THROW(t.evaluate("ln(0)"), runtime_error);
    EXPECT_THROW(t.evaluate("ln(-1)"), runtime_error);
    EXPECT_THROW(t.evaluate("sqrt(-1)"), runtime_error);
}

TEST(TranslatorErrors, UndefinedOrTooBig) {
    Translator t;
    EXPECT_THROW(t.evaluate("0^-1"), runtime_error);
    EXPECT_THROW(t.evaluate("(-8)^0.5"), runtime_error);
    EXPECT_THROW(t.evaluate("exp(1000)"), runtime_error);
}

TEST(TranslatorErrors, CalculateBrokenPostfix) {
    Translator t;
    vector<Token> broken;
    broken.push_back(Token(NUMBER, 1));
    broken.push_back(Token(OPERATOR, 0, "+"));
    EXPECT_THROW(t.calculate(broken), runtime_error);

    vector<Token> twoNumbers;
    twoNumbers.push_back(Token(NUMBER, 1));
    twoNumbers.push_back(Token(NUMBER, 2));
    EXPECT_THROW(t.calculate(twoNumbers), runtime_error);

    vector<Token> empty;
    EXPECT_THROW(t.calculate(empty), runtime_error);
}

// переменные
TEST(TranslatorVariables, TokenizeVariable) {
    Translator t;
    vector<Token> tokens = t.tokenize("x+1");
    ASSERT_EQ(tokens.size(), 3u);
    EXPECT_EQ(tokens[0].type, VARIABLE);
    EXPECT_EQ(tokens[0].text, "x");
}

TEST(TranslatorVariables, PostfixWithVariable) {
    Translator t;
    EXPECT_EQ(t.postfix_to_string(t.to_postfix(t.tokenize("x+y*2"))), "x y 2 * +");
}

TEST(TranslatorVariables, AssignAndUse) {
    Translator t;
    t.execute("x=5");
    t.execute("y=2");
    EXPECT_DOUBLE_EQ(t.execute("x+y"), 7);
}

TEST(TranslatorVariables, AssignReturnsValue) {
    Translator t;
    EXPECT_DOUBLE_EQ(t.execute("x = 2+3"), 5);
    EXPECT_DOUBLE_EQ(t.evaluate("x"), 5);
}

TEST(TranslatorVariables, UseInComplexExpression) {
    Translator t;
    t.execute("x = 3");
    EXPECT_DOUBLE_EQ(t.execute("x*x+1"), 10);
    EXPECT_DOUBLE_EQ(t.execute("2^x"), 8);
    EXPECT_DOUBLE_EQ(t.execute("sqrt(x*x)"), 3);
    EXPECT_DOUBLE_EQ(t.execute("-x"), -3);
}

TEST(TranslatorVariables, ReassignUsingOldValue) {
    Translator t;
    t.execute("x = 1");
    t.execute("x = x + 1");
    EXPECT_DOUBLE_EQ(t.evaluate("x"), 2);
}

TEST(TranslatorVariables, VariableFromVariable) {
    Translator t;
    t.execute("a = 4");
    t.execute("b = a * 2");
    EXPECT_DOUBLE_EQ(t.evaluate("b"), 8);
}

TEST(TranslatorVariables, NamesAreCaseInsensitive) {
    Translator t;
    t.execute("X = 4");
    EXPECT_DOUBLE_EQ(t.evaluate("x"), 4);
}

TEST(TranslatorVariables, LongName) {
    Translator t;
    t.execute("result = 10");
    EXPECT_DOUBLE_EQ(t.evaluate("result / 4"), 2.5);
}

TEST(TranslatorVariables, PostfixTextOfAssignment) {
    Translator t;
    string postfixText;
    t.execute("x = 2+3", postfixText);
    EXPECT_EQ(postfixText, "2 3 +");
}

TEST(TranslatorVariables, GetVariables) {
    Translator t;
    EXPECT_TRUE(t.get_variables().empty());
    t.execute("x = 1");
    t.execute("y = 2");
    EXPECT_EQ(t.get_variables().size(), 2u);
}

TEST(TranslatorVariables, TranslatorsDoNotShareVariables) {
    Translator a;
    Translator b;
    a.execute("x = 1");
    EXPECT_THROW(b.evaluate("x"), runtime_error);
}

TEST(TranslatorVariables, UnknownVariable) {
    Translator t;
    EXPECT_THROW(t.execute("x"), runtime_error);
    EXPECT_THROW(t.execute("2+y"), runtime_error);
}

TEST(TranslatorVariables, BadAssignmentLeftSide) {
    Translator t;
    EXPECT_THROW(t.execute("5 = 3"), runtime_error);
    EXPECT_THROW(t.execute("x+1 = 3"), runtime_error);
    EXPECT_THROW(t.execute("= 3"), runtime_error);
    EXPECT_THROW(t.execute("pi = 3"), runtime_error);
    EXPECT_THROW(t.execute("e = 3"), runtime_error);
    EXPECT_THROW(t.execute("sin = 3"), runtime_error);
    EXPECT_THROW(t.execute("(x) = 3"), runtime_error);
}

TEST(TranslatorVariables, BadAssignmentRightSide) {
    Translator t;
    EXPECT_THROW(t.execute("x ="), runtime_error);
    EXPECT_THROW(t.execute("x = 2+"), runtime_error);
    EXPECT_THROW(t.execute("x = y"), runtime_error);
    EXPECT_THROW(t.execute("x = y = 5"), runtime_error);
}

TEST(TranslatorVariables, FailedAssignmentKeepsOldValue) {
    Translator t;
    t.execute("x = 1");
    EXPECT_THROW(t.execute("x = 1/0"), runtime_error);
    EXPECT_DOUBLE_EQ(t.evaluate("x"), 1);
}

TEST(TranslatorVariables, FailedAssignmentDoesNotCreateVariable) {
    Translator t;
    EXPECT_THROW(t.execute("x = 1/0"), runtime_error);
    EXPECT_TRUE(t.get_variables().empty());
}

TEST(TranslatorVariables, MissingOperatorWithVariables) {
    Translator t;
    t.execute("x = 2");
    EXPECT_THROW(t.execute("2x"), runtime_error);
    EXPECT_THROW(t.execute("x x"), runtime_error);
    EXPECT_THROW(t.execute("x(2)"), runtime_error);
    EXPECT_THROW(t.execute("(x)x"), runtime_error);
}