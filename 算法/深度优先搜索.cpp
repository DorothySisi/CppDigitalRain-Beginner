#include <iostream>
#include <iomanip>
using namespace std;

/*

*/
////走迷宫
//int a[10][10];
//void f(int x, int y, int k)
//{
//	a[x][y] = k; //标记为已走过
//	if (y + 1 <= 4 && a[x][y + 1] == 0)
//	{
//		f(x, y + 1, k + 1); //向下走一步
//	}
//	if (x + 1 <= 4 && a[x + 1][y] == 0)  //向右走一步
//	{
//		f(x + 1, y, k + 1);
//	}
//	if (y - 1 >= 1 && a[x][y - 1] == 0) //向上走一步
//	{
//		f(x, y - 1, k + 1);  //向左走一步
//	}
//	if (x - 1 >= 1 && a[x - 1][y] == 0)  //向左走一步
//	{
//		f(x - 1, y, k + 1);  
//	}
//
//}

////回溯
//int n;
//char a[30][30];
//int path[410][3];
//void print(int k)
//{
//	for (int i = 1; i <= k; i++)
//	{
//		cout << "(" << path[k][1]
//			<< "," << path[k][2] << ") ";
//		if (i != k) cout << "->";
//	}
//	exit(0);
//}
//
//void dfs(int x, int y, int k)
//{
//	path[k][1] = x;
//	path[k][2] = y;
//	a[x][y] = '1';
//	if (x == n && y == n)
//	{
//		print(k);
//	}
//	if (a[x][y - 1] == '0') dfs(x, y - 1, k + 1);
//	if (a[x - 1][y] == '0') dfs(x - 1, y, k + 1);
//	if (a[x][y + 1] == '0') dfs(x, y + 1, k + 1);
//	if (a[x + 1][y] == '0') dfs(x + 1, y, k + 1);
//}
//
//int main()
//{
//	////走迷宫
//	//f(1, 1, 1);
//	//for (int i = 1; i <= 4; i++)
//	//{
//	//	for (int j = 1; j <= 4; j++)
//	//	{
//	//		cout << setw(5) << a[i][j] ;
//	//	}
//	//}
//
//	//走迷宫2.0 回溯
//	cin >> n;
//	for (int i = 1; i <= n; i++)
//	{
//		for (int j = 1; j <= n; j++)
//		{
//			cin >> a[i][j];
//		}
//	}
//	dfs(1, 1, 1);
//	return 0;
//}