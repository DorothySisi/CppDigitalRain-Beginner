#include <iostream>
using namespace std;

int factorial(int n)  // 递归函数
{
	int res;
	if (n == 1)
	{
		res = 1;
	}
	else
	{
		res = factorial(n - 1) + 3;
	}
	return res;
}

/*
题1:使用递归函数求解等比数列
描述:输入一个整数n，求出等比数列2481632.的第n项的值。
输入:一个整数n
输出:一个整数，等比数列的结果
输入样例:6
输出样例:64
*/
int Ti1(int n)  // 递归函数
{
	int res;
	if (n == 1)
	{
		res = 2;
	}
	else
	{
		res = 2 * Ti1(n - 1);
	}
	return res;
 }

/*
题2:使用递归函数求解阶乘(阶乘举例，5的阶乘:5!=5*4*3*2*1)
描述:输入一个整数n，求出n的阶乘结果:
输入:一个整数n
输出:一个整数，n!的结果
输入样例:5
输出样例:120
*/
int Ti2(int n)
{
	int res;
	if (n == 1)
	{
		res = 1;
	}
	else
	{
		res = n * Ti2(n - 1);
	}
	return res;
}

//int main()
//{
//	cout << Ti2(5)<<endl;  // 输出6的二项式展开
//	return 0;
//}