#include<iostream>

#include"SScene.h"
#include<string>
#include"GoldMinerScene.h"
//#include<time.h>


/*
《黄金矿工》
vs+easyx
*/


class SApp
{
public:
	SApp(int argc, char* argv[])
	{
		//初始化窗口
		initgraph(1080, 640);//删掉控制台窗口，EX_SHOWCONSOLE
	}

	~SApp()//释放资源，避免内存泄漏
	{
		if(m_scene)
		{
			delete m_scene;
		}
	}
	int run()
	{
		//设置帧率
		float fps = 1000 / 60.0;//每秒60帧，每帧16.666ms
		DWORD startTick = 0;//利用windows的时间函数，定义开始时间并赋值0


		//运行循环，利用时间函数，控制帧率
		while (m_isruning)
		{

			startTick = GetTickCount();//\获取当前时间赋值给startTick开始时间
		
			handleMsg();//处理消息

			BeginBatchDraw();
			if (m_scene) m_scene->draw();//判断场景不为空（避免空指针）上下两行代码构成**双缓冲绘制**
			EndBatchDraw();

			if(m_scene)m_scene->update();//判断场景不为空,更新

			auto realTick = GetTickCount() - startTick;//获取当前时间减去这一次循环的开始时间，就是每一次循环所花费的时间

			//如果电脑每帧实际运行和预期不符合，那就让线程睡眠，让CPU空闲
			if (realTick < fps)
			{
				Sleep(fps - realTick);
			}
		};
			
		return 0;
		
	}

	void handleMsg()
	{
		//抓取系统信息
		if (peekmessage(&m_msg))
		{
			if (m_msg.message == WM_KEYDOWN&&m_msg.vkcode==VK_ESCAPE)//如果抓取的信息是按键信息,且按的键是esc(.vkcode是按键值，VK_是指定的按键)
			{
				quit();
			}
		}
	}

	//停止运行
	void quit() {
		m_isruning = false;
	}

	void runScene(SScene* scene)//给自己的场景赋值
	{
		if (scene) {//判断传入的场景是否为空，不为空才初始化，赋值
			scene->init();
			m_scene = scene;
		}
	}



private:
	bool m_isruning{ true };

	ExMessage m_msg;

	SScene* m_scene;//创建自己的场景
};


int main(int argc,char*argv[])
{
	SApp app(argc, argv);

	app.runScene(new GoldMinerScene);

	return app.run();

}