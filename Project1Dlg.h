
// Project1Dlg.h: 헤더 파일
//

#pragma once

#include <atlimage.h>
#include <vector>


// CProject1Dlg 대화 상자
class CProject1Dlg : public CDialogEx
{
// 생성입니다.
public:
	CProject1Dlg(CWnd* pParent = nullptr);	// 표준 생성자입니다.

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_PROJECT1_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원입니다.


// 구현입니다.
protected:
	HICON m_hIcon;
	CImage m_originalImage;
	CImage m_edgeImage;
	bool m_updatingThreshold;

	// 생성된 메시지 맵 함수
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnBnClickedButtonLoadImage();
	afx_msg void OnBnClickedButtonEdgeDetect();
	afx_msg void OnBnClickedEdgeOption();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnEnChangeEditThreshold();
	void DrawImageInControl(UINT controlID, CImage& image);
	void UpdateEdgeImage();
	int GetThresholdValue() const;
	void SetThresholdValue(int value, bool updateSlider, bool updateEdit);
	void BuildGrayImage(std::vector<int>& gray, int width, int height);
	void ApplyCannyEdges(const std::vector<int>& gray, int width, int height, int threshold, std::vector<BYTE>& edges);
	void ApplySobelEdges(const std::vector<int>& gray, int width, int height, int threshold, std::vector<BYTE>& edges);
	void ApplyLaplacianEdges(const std::vector<int>& gray, int width, int height, int threshold, std::vector<BYTE>& edges);
	void ApplyLogEdges(const std::vector<int>& gray, int width, int height, int threshold, std::vector<BYTE>& edges);
	DECLARE_MESSAGE_MAP()
};
