#include <stdio.h>
#include <stdlib.h>
#include "graphinverselistutil.h"

/****************************************************************/
/* GraphInverseList* InitGraph(int num)							*/
/* 功能:初始化图												*/
/* 输入参数num:图中结点的个数									*/
/* 返回值:用逆邻接表表示的图									*/
/* 创建日期:2019-6-4						Author:Cyber Kaka	*/
/****************************************************************/
GraphInverseList* InitInverseGraph(int num)
{
	int i = 0;
	//首先申请图的空间,分配size,从而获得邻接表数组
	GraphInverseList *graphInverseList = (GraphInverseList *)malloc(sizeof(GraphInverseList));
	graphInverseList->size = num;
	graphInverseList->graphInverseListArray = NULL;
	//按照size的大小申请结点空间,每一个数组位置都保存一个结点
	graphInverseList->graphInverseListArray = (GraphInverseListNode*)malloc(sizeof(GraphInverseListNode)*num);
	//给图中结点内容初始化,数据域按序,权值为0,指针域为空
	for (i = 0; i < num; i++)
	{
		graphInverseList->graphInverseListArray[i].nodeno = -1;
		graphInverseList->graphInverseListArray[i].weight = 0;
		graphInverseList->graphInverseListArray[i].next = NULL;
	}
	return graphInverseList;
}

/****************************************************************/
/* void ReadInverseGraph(GraphInverseList* graphInverseList)	*/
/* 功能:将数据读入图中											*/
/* 输入参数graphInverseList:图									*/
/* 返回值:无													*/
/* 创建日期:2019-6-4						Author:Cyber Kaka	*/
/****************************************************************/
void ReadInverseGraph(GraphInverseList* graphInverseList)
{
	int vexBegin = 0;	//起点
	int vexEnd = 0;		//终点
	int weight = 0;		//边上权值
	GraphInverseListNode *tempNode = NULL;	//申请临时结点用于数据传输
	//输入方式为:起点 终点 权值,意思为起点--(权值)-->终点,当点为-1时,输入结束
	printf("请输入内容,输入方式为:起点 终点 边上权值,当点为-1时输入结束:\n");
	scanf_s("%d %d %d", &vexBegin, &vexEnd, &weight);

	while (vexBegin >= 0 && vexEnd >= 0)
	{
		tempNode = (GraphInverseListNode *)malloc(sizeof(GraphInverseListNode));
		tempNode->nodeno = vexBegin;
		tempNode->weight = weight;
		tempNode->next = NULL;

		//寻找需要插入结点的地方,这里为了方便就放在头部
		tempNode->next = graphInverseList->graphInverseListArray[vexEnd].next;
		graphInverseList->graphInverseListArray[vexEnd].next = tempNode;
		scanf_s("%d %d %d", &vexBegin, &vexEnd, &weight);
	}
}

/****************************************************************/
/* void WriteInverseGraph(GraphInverseList *graphInverseList)	*/
/* 功能:将图的结构显示出来										*/
/* 输入参数graphInverseList:图									*/
/* 返回值:无													*/
/* 创建日期:2019-6-4						Author:Cyber Kaka	*/
/****************************************************************/
void WriteInverseGraph(GraphInverseList *graphInverseList)
{
	int i = 0;	//用于循环体的计数器
	GraphInverseListNode *tempNode = NULL;	//指向当前逆邻接表结点的临时指针

	printf("图的结构如下(逆邻接表):\n");
	for (i = 0; i < graphInverseList->size; i++)
	{
		tempNode = graphInverseList->graphInverseListArray[i].next;

		//该顶点没有入边,直接看下一个顶点
		if (tempNode == NULL)
		{
			continue;
		}

		//遍历该顶点的整条逆邻接表,全部输出出来
		while (tempNode != NULL)
		{
			//逆邻接表里存的是前驱顶点,tempNode->nodeno 是这条边的起点
			printf("结点%d与结点%d有边相连,边的权值为%d\n", tempNode->nodeno, i, tempNode->weight);
			tempNode = tempNode->next;
		}
	}
}

/****************************************************************/
/* void BuildInverseGraph(GraphInverseList*, GraphList*)		*/
/* 功能:由邻接表派生逆邻接表(这样图只需要输入一次)			*/
/* 输入参数graphInverseList:已经初始化好的空逆邻接表			*/
/* 输入参数graphList:已经读入数据的邻接表						*/
/* 返回值:无													*/
/* 修改日期:2026-12-20										*/
/****************************************************************/
void BuildInverseGraph(GraphInverseList *graphInverseList, GraphList *graphList)
{
	int i = 0;	//用于循环体的计数器
	GraphListNode *edge = NULL;	//邻接表里的边
	GraphInverseListNode *inverseEdge = NULL;	//逆邻接表里的新结点

	for (i = 0; i < graphList->size && i < graphInverseList->size; i++)
	{
		edge = graphList->graphListArray[i].next;
		while (edge != NULL)
		{
			//把 i 作为 edge->nodeno 的前驱,头插到对应顶点的逆邻接表里
			inverseEdge = (GraphInverseListNode *)malloc(sizeof(GraphInverseListNode));
			inverseEdge->nodeno = i;
			inverseEdge->weight = edge->weight;
			inverseEdge->next = graphInverseList->graphInverseListArray[edge->nodeno].next;
			graphInverseList->graphInverseListArray[edge->nodeno].next = inverseEdge;
			edge = edge->next;
		}
	}
}
