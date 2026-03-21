#include <iostream>
using namespace std;

/*
*简单工厂设计模式

*什么是简单工厂
  简单工厂模式属于类的创建型模式,又叫做静态工厂方法模式。
  通过专门定义一个类来负责创建其他类的实例，被创建的实例通常都具有共同的父类。

*为什么使用简单工厂
  减少客户程序对类创建过程的依赖

*简单工厂实现步骤
  1.提供一个工厂类:		负责实现创建所有实例的内部逻辑。可被外界直接调用，创建所需的产品对象。
  2.提供一个抽象产品类: 简单工厂模式所创建的所有对象的父类，它负责描述所有实例所共有的公共接口。
  3.提供一个具体产品类: 简单工厂模式所创建的具体实例对象
*/

//简易计算器
//抽象产品类
class Operation
{
public:
	double m_leftValue;
	double m_rightValue;
	virtual double GetResult() = 0;
};
//具体产品类
class AddOperation : public Operation
{
public:
	double GetResult()
	{
		return m_leftValue + m_rightValue;
	}
};
class SubtractOperation : public Operation
{
public:
	double GetResult()
	{
		return m_leftValue - m_rightValue;
	}
};
class MultiplyOperation : public Operation
{
public:
	double GetResult()
	{
		return m_leftValue * m_rightValue;
	}
};
class DivideOperation : public Operation
{
public:
	double GetResult()
	{
		return m_leftValue / m_rightValue;
	}
};
////添加一个取余 只需要添加一个类即可
//class ModuloOperation : public Operation
//{
//public:
//	double GetResult()
//	{
//		return m_leftValue % m_rightValue;
//	}
//};

//工厂类
class OperationFactory
{
public:
	static Operation* CreateOperation(char c)
	{
		switch (c)
		{
		case '+':
			return new AddOperation();  //创建加法运算对象
		case '-':
			return new SubtractOperation();  //创建减法运算对象
		case '*':
			return new MultiplyOperation();  //创建乘法运算对象
		case '/':
		//	return new DivideOperation();  //创建除法运算对象
		//case '%':
		//	return new ModuloOperation();  //创建取余运算对象
		default:
			return NULL;
		}
	}
};


//int main()
//{
//	Operation* add = OperationFactory::CreateOperation('+');  //创建加法运算对象
//	add->m_leftValue = 10;
//	add->m_rightValue = 5;
//	cout << "10 + 5 = " << add->GetResult() << endl;  //输出结果
//	return 0;
//}