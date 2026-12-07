//*****************************************************************************
// FILE:            Win-MTR-2030Options.cpp
//
//
//*****************************************************************************

#include "Win-MTR-2030Global.h"
#include "Win-MTR-2030Options.h"
#include "Win-MTR-2030License.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


//*****************************************************************************
// BEGIN_MESSAGE_MAP
//
// 
//*****************************************************************************
BEGIN_MESSAGE_MAP(WinMTROptions, CDialog)
	ON_BN_CLICKED(ID_LICENSE, OnLicense)
	ON_WM_CTLCOLOR()
	ON_WM_SETTINGCHANGE()
END_MESSAGE_MAP()


//*****************************************************************************
// WinMTROptions::DoDataExchange
//
// 
//*****************************************************************************
void WinMTROptions::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT_SIZE, m_editSize);
	DDX_Control(pDX, IDC_EDIT_INTERVAL, m_editInterval);
	DDX_Control(pDX, IDC_EDIT_MAX_LRU, m_editMaxLRU);
	DDX_Control(pDX, IDC_CHECK_DNS, m_checkDNS);
}


//*****************************************************************************
// WinMTROptions::OnInitDialog
//
// 
//*****************************************************************************
BOOL WinMTROptions::OnInitDialog() 
{
	CDialog::OnInitDialog();
	WinMTRRefreshTheme();
	WinMTRApplyThemeToWindow(this);
	WinMTRApplyThemeToChildren(this);
	
	char strtmp[20];
	
	sprintf(strtmp, "%.1f", interval);
	m_editInterval.SetWindowText(strtmp);
	
	sprintf(strtmp, "%d", pingsize);
	m_editSize.SetWindowText(strtmp);
	
	sprintf(strtmp, "%d", maxLRU);
	m_editMaxLRU.SetWindowText(strtmp);

	m_checkDNS.SetCheck(useDNS);
 CComboBox* combo = (CComboBox*)GetDlgItem(IDC_PROBE_MODE);
 combo->AddString("ICMP"); combo->AddString("TCP"); combo->AddString("UDP");
 combo->SetCurSel(mode);
 SetDlgItemInt(IDC_TARGET_PORT, port, FALSE);
 SetDlgItemInt(IDC_DURATION, seconds, FALSE);
 SetDlgItemInt(IDC_CYCLES, cycles, FALSE);
	
	m_editInterval.SetFocus();
	return FALSE;
}


//*****************************************************************************
// WinMTROptions::OnOK
//
// 
//*****************************************************************************
void WinMTROptions::OnOK() 
{
	char tmpstr[20];
	
	useDNS = m_checkDNS.GetCheck();

	m_editInterval.GetWindowText(tmpstr, 20);
	interval = atof(tmpstr);

	m_editSize.GetWindowText(tmpstr, 20);
	pingsize = atoi(tmpstr);
	
	m_editMaxLRU.GetWindowText(tmpstr, 20);
	maxLRU = atoi(tmpstr);

 BOOL okPort, okSeconds, okCycles;
 UINT newPort = GetDlgItemInt(IDC_TARGET_PORT, &okPort, FALSE);
 UINT newSeconds = GetDlgItemInt(IDC_DURATION, &okSeconds, FALSE);
 UINT newCycles = GetDlgItemInt(IDC_CYCLES, &okCycles, FALSE);
 if(!okPort || !okSeconds || !okCycles || newPort > 65535 || newSeconds > 86400 || newCycles > 1000000 || !(interval >= 0.1 && interval <= 3600) || pingsize < 0 || pingsize > 65500 || maxLRU < 1 || maxLRU > 10000) {
  AfxMessageBox("Invalid settings. Check interval, packet size, port and limits."); return;
 }
 mode = ((CComboBox*)GetDlgItem(IDC_PROBE_MODE))->GetCurSel();
 port = newPort; seconds = newSeconds; cycles = newCycles;
 CDialog::OnOK();
}

//*****************************************************************************
// WinMTROptions::OnLicense
//
// 
//*****************************************************************************
void WinMTROptions::OnLicense() 
{
	WinMTRLicense mtrlicense;
	mtrlicense.DoModal();
}

HBRUSH WinMTROptions::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH brush = WinMTRHandleCtlColor(pDC, pWnd, nCtlColor);
	if(brush) return brush;
	return CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
}

void WinMTROptions::OnSettingChange(UINT uFlags, LPCTSTR lpszSection)
{
	CDialog::OnSettingChange(uFlags, lpszSection);
	WinMTRRefreshTheme();
	WinMTRApplyThemeToWindow(this);
	WinMTRApplyThemeToChildren(this);
	Invalidate(TRUE);
}
