#ifndef MTHREAD_H
#define MTHREAD_H


#include <windows.h>
class MThread {
protected:
	HANDLE		m_hThread;
	DWORD		m_idThread;

public:
	MThread();
	virtual ~MThread();
	void Create();
	void Destroy();

	HANDLE GetThreadHandle()	{ return m_hThread; }
	DWORD GetThreadID()			{ return m_idThread; }

	static DWORD WINAPI ThreadProc(LPVOID lpParameter);

	virtual void OnCreate()		{}
	virtual void OnDestroy()	{}
	virtual void Run()			{}
};

#endif
