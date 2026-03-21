#include <iostream>
using namespace std;
/*
*工厂模式
	*什么是工厂模式
		工厂方法模式同样属于类的创建型模式又被称为多态工厂模式 。
		工厂方法模式的意义是 定义一个创建产品对象的工厂接口，将实际创建工作推迟到子类当中。
		核心工厂类不再负责产品的创建，这样核心类成为一个抽象工厂角色，仅负责具体工厂子类 必须实现的接口，
		这样进一步抽象化的好处是使得工厂方法模式可以使系统在不修改具体工 厂角色的情况下引进新的产品
	*为什么使用工厂模式
		工厂方法模式与简单工厂模式在结构上的不同不是很明显。
		工厂方法类的核心是一个抽象工厂类，而简单工厂模式把核心放在一个具体类上。 
		工厂方法模式之所以有一个别名叫多态性工厂模式是因为具体工厂类都有共同的接口， 或者有共同的抽象父类。
		当系统扩展需要添加新的产品对象时，仅仅需要添加一个具体对象以及一个具体工厂对象，
		原有工厂对象不需要进行任何修改，也不需要修改客户端,很好的符合了“开放-封闭”原则。
		而简单工厂模式在添加新产品对象后不得不修改工厂方法，扩展性不好。
		工厂方法模式退化后可以演变成简单工厂模式。
	*工厂模式实现步骤
		1.提供一个抽象工厂类 :		所有具体工厂类的父类
		2.提供与产品对应的工厂类:	负责实例化产品对象
		3.提供一个抽象产品类:		所有产品的父类
		4.提供一个或多个产品类:		工厂方法模式所创建的具体实例对象!
*/

//造火箭 造飞机

//抽象产品类
class AbstractProduct
{
	public:
		virtual ~AbstractProduct() {};
		virtual void makeProduct() = 0;  //虚函数，由子类实现
};

//抽象工厂类
class AbstractFactory
{
	public:
		virtual ~AbstractFactory() {};
		virtual AbstractProduct* CreateProduct() = 0;
};

//具体产品类

//飞机
class PlaneProduct : public AbstractProduct     //飞机产品类
{
	public:
		void makeProduct()
		{
			cout << "造飞机" << endl;
		}
};
class PlaneFactory : public AbstractFactory    //飞机工厂类
{
	AbstractProduct* CreateProduct()  //创建飞机产品对象
	{
		return new PlaneProduct;  //返回飞机产品对象
	}
};

//火箭
class RocketProduct : public AbstractProduct
{
	public:
		void makeProduct()
		{
			cout << "造火箭" << endl;
		}
};

class RocketFactory : public AbstractFactory
{
	AbstractProduct* CreateProduct()  //创建火箭产品对象
	{
		return new RocketProduct;  //返回火箭产品对象
	}
};

void test(AbstractFactory* factory, AbstractProduct* product)  //测试工厂方法模式
{
	factory->CreateProduct();  //调用工厂方法，创建产品对象
	product->makeProduct();  //调用产品对象的makeProduct()方法
}

//int main()
//{
//	AbstractFactory* factory = new PlaneFactory;   //创建飞机工厂对象
//	AbstractProduct* product = factory->CreateProduct();  //创建飞机产品对象
//	product->makeProduct();  //造飞机
//
//	factory = new RocketFactory;   //创建火箭工厂对象
//	product = factory->CreateProduct();  //创建火箭产品对象
//	product->makeProduct();  //造火箭
//
//	delete factory;  //释放工厂对象
//	delete product;  //释放产品对象
//
//	return 0;
//}