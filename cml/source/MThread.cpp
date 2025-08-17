#include "stdafx.h"
#include "MThread.h"

// MThread class /////////////////////////////////////////////////////////////////////
MThread::MThread() 
{ 
	m_hThread = NULL;
	m_idThread = 0;
}

MThread::~MThread()
{
	if (m_hThread)
		Destroy();
}

void MThread::Create()
{
//	OutputDebugString("<THREAD_CREATE/>\n");
	m_hThread = CreateThread(NULL, 0, ThreadProc, this, 0, &m_idThread); 
	OnCreate();
}

void MThread::Destroy()
{
	OnDestroy();
	if (m_hThread) {
		WaitForSingleObject(m_hThread, INFINITE);
		CloseHandle(m_hThread);
		m_hThread = NULL;
	}
//	OutputDebugString("<THREAD_DESTROY/>\n");
}

DWORD WINAPI MThread::ThreadProc(LPVOID pParam)
{
//	OutputDebugString("<MTHREAD_BEGIN>\n");
	MThread* pThread = (MThread*)pParam;

	pThread->Run();

//	OutputDebugString("</MTHREAD_END>\n");
	ExitThread(0);
	return (0);
}

