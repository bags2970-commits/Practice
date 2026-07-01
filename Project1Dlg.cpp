
// Project1Dlg.cpp: 구현 파일
//

#include "pch.h"
#include "framework.h"
#include "Project1.h"
#include "Project1Dlg.h"
#include "afxdialogex.h"

#include <algorithm>
#include <cmath>
#include <vector>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// 응용 프로그램 정보에 사용되는 CAboutDlg 대화 상자입니다.

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

// 구현입니다.
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CProject1Dlg 대화 상자



CProject1Dlg::CProject1Dlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_PROJECT1_DIALOG, pParent)
	, m_updatingThreshold(false)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CProject1Dlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CProject1Dlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_BUTTON_LOAD_IMAGE, &CProject1Dlg::OnBnClickedButtonLoadImage)
	ON_BN_CLICKED(IDC_BUTTON_EDGE_DETECT, &CProject1Dlg::OnBnClickedButtonEdgeDetect)
	ON_BN_CLICKED(IDC_CHECK_CANNY, &CProject1Dlg::OnBnClickedEdgeOption)
	ON_BN_CLICKED(IDC_CHECK_SOBEL, &CProject1Dlg::OnBnClickedEdgeOption)
	ON_BN_CLICKED(IDC_CHECK_LAPLACIAN, &CProject1Dlg::OnBnClickedEdgeOption)
	ON_BN_CLICKED(IDC_CHECK_LOG, &CProject1Dlg::OnBnClickedEdgeOption)
	ON_WM_HSCROLL()
	ON_EN_CHANGE(IDC_EDIT_THRESHOLD, &CProject1Dlg::OnEnChangeEditThreshold)
END_MESSAGE_MAP()


// CProject1Dlg 메시지 처리기

BOOL CProject1Dlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 시스템 메뉴에 "정보..." 메뉴 항목을 추가합니다.

	// IDM_ABOUTBOX는 시스템 명령 범위에 있어야 합니다.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != nullptr)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// 이 대화 상자의 아이콘을 설정합니다.  응용 프로그램의 주 창이 대화 상자가 아닐 경우에는
	//  프레임워크가 이 작업을 자동으로 수행합니다.
	SetIcon(m_hIcon, TRUE);			// 큰 아이콘을 설정합니다.
	SetIcon(m_hIcon, FALSE);		// 작은 아이콘을 설정합니다.

	CSliderCtrl* pSlider = reinterpret_cast<CSliderCtrl*>(GetDlgItem(IDC_SLIDER_THRESHOLD));
	if (pSlider != nullptr)
	{
		pSlider->SetRange(0, 255);
		pSlider->SetTicFreq(32);
	}

	CheckDlgButton(IDC_CHECK_CANNY, BST_CHECKED);
	CheckDlgButton(IDC_CHECK_SOBEL, BST_UNCHECKED);
	CheckDlgButton(IDC_CHECK_LAPLACIAN, BST_UNCHECKED);
	CheckDlgButton(IDC_CHECK_LOG, BST_UNCHECKED);
	SetThresholdValue(128, true, true);

	return TRUE;  // 포커스를 컨트롤에 설정하지 않으면 TRUE를 반환합니다.
}

void CProject1Dlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// 대화 상자에 최소화 단추를 추가할 경우 아이콘을 그리려면
//  아래 코드가 필요합니다.  문서/뷰 모델을 사용하는 MFC 애플리케이션의 경우에는
//  프레임워크에서 이 작업을 자동으로 수행합니다.

void CProject1Dlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this);

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
		DrawImageInControl(IDC_PICTURE_ORIGINAL, m_originalImage);
		DrawImageInControl(IDC_PICTURE_EDGE, m_edgeImage);
	}
}

HCURSOR CProject1Dlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}


void CProject1Dlg::DrawImageInControl(UINT controlID, CImage& image)
{
	if (image.IsNull())
	{
		return;
	}

	CWnd* pPicture = GetDlgItem(controlID);
	if (pPicture == nullptr)
	{
		return;
	}

	CRect area;
	pPicture->GetWindowRect(&area);
	ScreenToClient(&area);
	area.DeflateRect(1, 1);

	const int imageWidth = image.GetWidth();
	const int imageHeight = image.GetHeight();
	if (imageWidth <= 0 || imageHeight <= 0 || area.Width() <= 0 || area.Height() <= 0)
	{
		return;
	}

	const double scaleX = static_cast<double>(area.Width()) / imageWidth;
	const double scaleY = static_cast<double>(area.Height()) / imageHeight;
	const double scale = scaleX < scaleY ? scaleX : scaleY;
	const int drawWidth = static_cast<int>(imageWidth * scale);
	const int drawHeight = static_cast<int>(imageHeight * scale);
	const int drawX = area.left + (area.Width() - drawWidth) / 2;
	const int drawY = area.top + (area.Height() - drawHeight) / 2;

	CClientDC dc(this);
	image.StretchBlt(dc.GetSafeHdc(), drawX, drawY, drawWidth, drawHeight);
}

void CProject1Dlg::OnBnClickedButtonLoadImage()
{
	CFileDialog dlg(
		TRUE,
		nullptr,
		nullptr,
		OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST,
		_T("Image Files (*.bmp;*.jpg;*.jpeg;*.png;*.gif)|*.bmp;*.jpg;*.jpeg;*.png;*.gif|All Files (*.*)|*.*||"),
		this);

	if (dlg.DoModal() != IDOK)
	{
		return;
	}

	if (!m_originalImage.IsNull())
	{
		m_originalImage.Destroy();
	}
	if (!m_edgeImage.IsNull())
	{
		m_edgeImage.Destroy();
	}

	HRESULT hr = m_originalImage.Load(dlg.GetPathName());
	if (FAILED(hr))
	{
		AfxMessageBox(_T("Failed to load the image."));
		return;
	}

	UpdateEdgeImage();
}

void CProject1Dlg::OnBnClickedButtonEdgeDetect()
{
	UpdateEdgeImage();
}

void CProject1Dlg::OnBnClickedEdgeOption()
{
	UpdateEdgeImage();
}

void CProject1Dlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	CSliderCtrl* pSlider = reinterpret_cast<CSliderCtrl*>(GetDlgItem(IDC_SLIDER_THRESHOLD));

	if (pSlider != nullptr && pScrollBar != nullptr && pScrollBar->GetSafeHwnd() == pSlider->GetSafeHwnd())
	{
		SetThresholdValue(pSlider->GetPos(), false, true);

		if (nSBCode == TB_ENDTRACK || nSBCode == SB_ENDSCROLL)
		{
			UpdateEdgeImage();
		}
	}

	CDialogEx::OnHScroll(nSBCode, nPos, pScrollBar);
}

void CProject1Dlg::OnEnChangeEditThreshold()
{
	if (m_updatingThreshold)
	{
		return;
	}

	SetThresholdValue(GetThresholdValue(), true, false);
	UpdateEdgeImage();
}

int CProject1Dlg::GetThresholdValue() const
{
	CString text;
	CWnd* pEdit = GetDlgItem(IDC_EDIT_THRESHOLD);
	if (pEdit != nullptr)
	{
		pEdit->GetWindowText(text);
	}

	int value = _ttoi(text);
	if (value < 0)
	{
		value = 0;
	}
	if (value > 255)
	{
		value = 255;
	}
	return value;
}

void CProject1Dlg::SetThresholdValue(int value, bool updateSlider, bool updateEdit)
{
	if (value < 0)
	{
		value = 0;
	}
	if (value > 255)
	{
		value = 255;
	}

	m_updatingThreshold = true;
	if (updateSlider)
	{
		CSliderCtrl* pSlider = reinterpret_cast<CSliderCtrl*>(GetDlgItem(IDC_SLIDER_THRESHOLD));
		if (pSlider != nullptr)
		{
			pSlider->SetPos(value);
		}
	}
	if (updateEdit)
	{
		CString text;
		text.Format(_T("%d"), value);
		SetDlgItemText(IDC_EDIT_THRESHOLD, text);
	}
	m_updatingThreshold = false;
}

void CProject1Dlg::BuildGrayImage(std::vector<int>& gray, int width, int height)
{
	gray.assign(width * height, 0);
	for (int y = 0; y < height; ++y)
	{
		for (int x = 0; x < width; ++x)
		{
			COLORREF color = m_originalImage.GetPixel(x, y);
			gray[y * width + x] = (GetRValue(color) + GetGValue(color) + GetBValue(color)) / 3;
		}
	}
}

void CProject1Dlg::ApplySobelEdges(const std::vector<int>& gray, int width, int height, int threshold, std::vector<BYTE>& edges)
{
	for (int y = 1; y < height - 1; ++y)
	{
		for (int x = 1; x < width - 1; ++x)
		{
			const int gx = -gray[(y - 1) * width + (x - 1)] + gray[(y - 1) * width + (x + 1)]
				- 2 * gray[y * width + (x - 1)] + 2 * gray[y * width + (x + 1)]
				- gray[(y + 1) * width + (x - 1)] + gray[(y + 1) * width + (x + 1)];
			const int gy = -gray[(y - 1) * width + (x - 1)] - 2 * gray[(y - 1) * width + x] - gray[(y - 1) * width + (x + 1)]
				+ gray[(y + 1) * width + (x - 1)] + 2 * gray[(y + 1) * width + x] + gray[(y + 1) * width + (x + 1)];
			const int magnitude = static_cast<int>(std::sqrt(static_cast<double>(gx * gx + gy * gy)));
			if (magnitude >= threshold * 4)
			{
				edges[y * width + x] = 255;
			}
		}
	}
}

void CProject1Dlg::ApplyCannyEdges(const std::vector<int>& gray, int width, int height, int threshold, std::vector<BYTE>& edges)
{
	std::vector<int> blurred(width * height, 0);
	for (int y = 1; y < height - 1; ++y)
	{
		for (int x = 1; x < width - 1; ++x)
		{
			blurred[y * width + x] = (gray[(y - 1) * width + (x - 1)] + 2 * gray[(y - 1) * width + x] + gray[(y - 1) * width + (x + 1)]
				+ 2 * gray[y * width + (x - 1)] + 4 * gray[y * width + x] + 2 * gray[y * width + (x + 1)]
				+ gray[(y + 1) * width + (x - 1)] + 2 * gray[(y + 1) * width + x] + gray[(y + 1) * width + (x + 1)]) / 16;
		}
	}

	std::vector<BYTE> strong(width * height, 0);
	const int lowThreshold = threshold * 3;
	const int highThreshold = threshold * 6;
	for (int y = 1; y < height - 1; ++y)
	{
		for (int x = 1; x < width - 1; ++x)
		{
			const int gx = -blurred[(y - 1) * width + (x - 1)] + blurred[(y - 1) * width + (x + 1)]
				- 2 * blurred[y * width + (x - 1)] + 2 * blurred[y * width + (x + 1)]
				- blurred[(y + 1) * width + (x - 1)] + blurred[(y + 1) * width + (x + 1)];
			const int gy = -blurred[(y - 1) * width + (x - 1)] - 2 * blurred[(y - 1) * width + x] - blurred[(y - 1) * width + (x + 1)]
				+ blurred[(y + 1) * width + (x - 1)] + 2 * blurred[(y + 1) * width + x] + blurred[(y + 1) * width + (x + 1)];
			const int magnitude = static_cast<int>(std::sqrt(static_cast<double>(gx * gx + gy * gy)));
			if (magnitude >= highThreshold)
			{
				strong[y * width + x] = 255;
				edges[y * width + x] = 255;
			}
			else if (magnitude >= lowThreshold)
			{
				edges[y * width + x] = 128;
			}
		}
	}

	for (int y = 1; y < height - 1; ++y)
	{
		for (int x = 1; x < width - 1; ++x)
		{
			if (edges[y * width + x] != 128)
			{
				continue;
			}
			bool connected = false;
			for (int dy = -1; dy <= 1 && !connected; ++dy)
			{
				for (int dx = -1; dx <= 1; ++dx)
				{
					if (strong[(y + dy) * width + (x + dx)] == 255)
					{
						connected = true;
						break;
					}
				}
			}
			edges[y * width + x] = connected ? 255 : 0;
		}
	}
}

void CProject1Dlg::ApplyLaplacianEdges(const std::vector<int>& gray, int width, int height, int threshold, std::vector<BYTE>& edges)
{
	for (int y = 1; y < height - 1; ++y)
	{
		for (int x = 1; x < width - 1; ++x)
		{
			const int lap = -4 * gray[y * width + x] + gray[(y - 1) * width + x] + gray[(y + 1) * width + x]
				+ gray[y * width + (x - 1)] + gray[y * width + (x + 1)];
			if (std::abs(lap) >= threshold)
			{
				edges[y * width + x] = 255;
			}
		}
	}
}

void CProject1Dlg::ApplyLogEdges(const std::vector<int>& gray, int width, int height, int threshold, std::vector<BYTE>& edges)
{
	std::vector<int> blurred(width * height, 0);
	const int kernel[5][5] = {
		{ 1,  4,  6,  4, 1 },
		{ 4, 16, 24, 16, 4 },
		{ 6, 24, 36, 24, 6 },
		{ 4, 16, 24, 16, 4 },
		{ 1,  4,  6,  4, 1 }
	};

	for (int y = 2; y < height - 2; ++y)
	{
		for (int x = 2; x < width - 2; ++x)
		{
			int sum = 0;
			for (int ky = -2; ky <= 2; ++ky)
			{
				for (int kx = -2; kx <= 2; ++kx)
				{
					sum += gray[(y + ky) * width + (x + kx)] * kernel[ky + 2][kx + 2];
				}
			}
			blurred[y * width + x] = sum / 256;
		}
	}

	ApplyLaplacianEdges(blurred, width, height, threshold, edges);
}

void CProject1Dlg::UpdateEdgeImage()
{
	if (m_originalImage.IsNull())
	{
		return;
	}

	const bool useCanny = IsDlgButtonChecked(IDC_CHECK_CANNY) == BST_CHECKED;
	const bool useSobel = IsDlgButtonChecked(IDC_CHECK_SOBEL) == BST_CHECKED;
	const bool useLaplacian = IsDlgButtonChecked(IDC_CHECK_LAPLACIAN) == BST_CHECKED;
	const bool useLog = IsDlgButtonChecked(IDC_CHECK_LOG) == BST_CHECKED;
	if (!useCanny && !useSobel && !useLaplacian && !useLog)
	{
		if (!m_edgeImage.IsNull())
		{
			m_edgeImage.Destroy();
		}
		Invalidate(FALSE);
		return;
	}

	const int width = m_originalImage.GetWidth();
	const int height = m_originalImage.GetHeight();
	std::vector<int> gray;
	BuildGrayImage(gray, width, height);

	std::vector<BYTE> edges(width * height, 0);
	const int threshold = GetThresholdValue();
	if (useCanny)
	{
		ApplyCannyEdges(gray, width, height, threshold, edges);
	}
	if (useSobel)
	{
		ApplySobelEdges(gray, width, height, threshold, edges);
	}
	if (useLaplacian)
	{
		ApplyLaplacianEdges(gray, width, height, threshold, edges);
	}
	if (useLog)
	{
		ApplyLogEdges(gray, width, height, threshold, edges);
	}

	if (!m_edgeImage.IsNull())
	{
		m_edgeImage.Destroy();
	}
	if (!m_edgeImage.Create(width, height, 24))
	{
		AfxMessageBox(_T("Failed to create the edge image."));
		return;
	}

	for (int y = 0; y < height; ++y)
	{
		for (int x = 0; x < width; ++x)
		{
			const BYTE value = edges[y * width + x] > 0 ? 255 : 0;
			m_edgeImage.SetPixel(x, y, RGB(value, value, value));
		}
	}

	Invalidate(FALSE);
	I need to get off work
}
