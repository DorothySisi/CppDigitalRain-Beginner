#include <iostream>
using namespace std;

/*
 *原型模式
	 *什么是原型模式
			用原型实例指定创建对象的种类，并通过拷贝这些原型创建新的对象，
			简单理解就是“克隆指定对象”
	 *为什么使用原型模式
		某些结构复杂的对象的创建工作中由于需求的变化，
		这些对象经常面临着剧烈的变化，但是他们却拥有比较稳定一致的接口。
		此时便可以使用原型模式。
 *原型模式实现步骤
	1.提供一个抽象原型类:规定了具体原型对象必须实现的接口。
	2.提供多个具体原型类:实现抽象原型类的 clone()方法，它是可被复制的对象。
	3.提供访问类:使用具体原型类中的 clone()方法来复制新的对象。

 *创建型模式总结
	 *工厂模式模式	:单个类的对象创建工作
	 *抽象工厂模式	:多个类的对象创建工作
	 *单例模式		:类的全局对象创建工作
	 *建造者模式	:复杂类的对象创建工作
	 *原型模式		:自身类的克隆工作
*/

//抽象原型类
class Monkey
{
	public:
		Monkey() = default;  //默认构造函数
		virtual ~Monkey() {}  //默认析构函数
		virtual Monkey* Clone() = 0;  //克隆方法
		virtual void Play() = 0;  //显示方法
};

//变化
class SunWuKong :public Monkey
{
	public:
		SunWuKong(string name) :m_name(name)  //构造函数
		{

		}

		SunWuKong(const SunWuKong& other)  //拷贝构造函数
		{
			//深浅拷贝
			m_name = other.m_name;   //浅拷贝
			//一旦拷贝的对象当中含有指针，并且做了内存申请，必须采用深拷贝
		}

		void Play()  //显示方法
		{
			cout << m_name << "在玩金箍棒" << endl;
		}

		Monkey* Clone()  //克隆方法
		{
			return new SunWuKong(*this);  //深拷贝
			
		}
	private:
		string m_name;
		

};

//int main()
//{
//	Monkey* monkey = new SunWuKong("孙悟空");
//	Monkey* monkey1 = monkey->Clone();
//	Monkey* monkey2 = monkey->Clone();
//	monkey1->Play();
//	monkey2->Play();
//	delete monkey;
//	delete monkey1;
//	delete monkey2;
//	return 0;
//}