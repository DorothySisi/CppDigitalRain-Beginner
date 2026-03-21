#include <iostream>
#include <string>
using namespace std;

/*
 * 装饰模式
	* 什么是装饰模式
		装饰(Decorator)模式又叫做包装模式。
		通过一种对客户端透明的方式来扩展对象的功能，
		是继承关系的一个替换方案。
		装饰模式就是把要添加的附加功能分别放在单独的类中，
		并让这个类包含它要装饰的对象，
		当需要执行时，客户端就可以有选择地、按顺序地使用装饰功能包装对象。
	* 为什么使用装饰模式
		装饰模式可以动态的给一个对象添加一些额外的职责。
		就增加功能来说，此模式比生成子类更为灵活,通过子类继承的方式，
		但是如果后续继续增加功能的话，便要继续继承现有的类，
		如此就会使继承的层次越来越深，不利与代码的维护和可读性。
		故最好的方式便是通过装饰者模式来完成。
	* 装饰模式实现步骤
		1.提供一个抽象组件类		:抽象被装饰者的行为
		2.提供一个或多个具体组件类	:被装饰者的行为具体实现
		3.提供一个抽象装饰器类		:抽象组件指针与抽象组件一致接口
		4.提供一个具体的装饰器类	:为具体组件附加责任
*/

//美女穿衣打扮
//抽象组件类
class AbstractComponent
{
	public:
		virtual void show() = 0;
		string pStr;
};

class Girl : public AbstractComponent
{
	public:
		Girl()
		{
			this->pStr = "啥也没穿";
		}
		void show()
		{
			cout << this->pStr << endl;
		}
};

//抽象装饰器类
class AbstractDecorate : public AbstractComponent
{
	public:
		virtual void show() = 0;
	protected:
		AbstractComponent* pBase;
};

//超短裙
class MiniSkirt : public AbstractDecorate
{
	public:
		MiniSkirt(AbstractComponent* pBase)
		{
			this->pBase = pBase;   //装饰者持有被装饰者的指针
		}
		void show()
		{
			this->pStr= this->pBase->pStr + "穿超短裙";  //装饰者的行为
			cout<<this->pStr<<endl;
		}
};

class BlackSilk : public AbstractDecorate
{
	public:
		BlackSilk(AbstractComponent* pBase)
		{
			this->pBase = pBase;
		}
		void show()
		{
			this->pStr = this->pBase->pStr + "穿黑丝";
			cout << this->pStr << endl;
		}
};

//int main()
//{
//	Girl* pG = new Girl;
//	pG->show();
//
//	MiniSkirt* pMS = new MiniSkirt(pG);
//	pMS->show();
//
//	BlackSilk* pBS = new BlackSilk(pG);
//	pBS->show();
//
//	delete pG;
//	delete pMS;
//	delete pBS;
//	return 0;
//}