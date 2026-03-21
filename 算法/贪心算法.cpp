#include <iostream>
//#include <bits/stdc++.h>
using namespace std;

/*

*/

//int main()
//{
//	int a[510]= {0};  //a[i]表示第i个物品的价值
//	int r, n, s = 0;  //s为总价值
//	cin >> n >> r;  //输入物品个数和背包容量
//	for (int i = 1; i <= n; i++)  //输入物品价值
//	{
//		cin >> a[i];  //输入物品价值
//	}
//	sort(a + 1, a + n + 1);  //排序
//	for (int i = 1; i <= n; i++)  //计算前r个物品的价值
//	{
//		if (i >= r + 1)  //如果第i个物品不在前r个物品中，则价值为0
//		{
//			a[i] += a[i] + a[i - r];  //计算第i个物品的价值
//		}
//		s = s + a[i];  //计算总价值
//	cout << s << endl;   //输出结果
//	return 0;
//}