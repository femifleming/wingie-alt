/* ------------------------------------------------------------
author: "Meng Qi", "Dave Seidel"
copyright: "(c)Meng Qi 2020"
license: "BSD"
name: "Wingie"
version: "3.1"
Code generated with Faust 2.88.0 (https://faust.grame.fr)
Compilation options: -lang cpp -i -fpga-mem-th 4 -ct 1 -cn StockDsp -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0
------------------------------------------------------------ */

#ifndef  __StockDsp_H__
#define  __StockDsp_H__

#ifndef FAUSTFLOAT
#define FAUSTFLOAT float
#endif 

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <math.h>
#ifndef FAUST_INT_WRAP
#define FAUST_INT_WRAP
inline int faust_wrap_add(int a, int b) { return int((unsigned int)a + (unsigned int)b); }
inline int faust_wrap_sub(int a, int b) { return int((unsigned int)a - (unsigned int)b); }
inline int faust_wrap_mul(int a, int b) { return int((unsigned int)a * (unsigned int)b); }
#endif


#ifndef FAUSTCLASS 
#define FAUSTCLASS StockDsp
#endif

#ifdef __APPLE__ 
#define exp10f __exp10f
#define exp10 __exp10
#endif

#if defined(_WIN32)
#define RESTRICT __restrict
#else
#define RESTRICT __restrict__
#endif

static float StockDsp_faustpower2_f(float value) {
	return value * value;
}

class StockDsp : public dsp {
	
 private:
	
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst0;
	float fConst1;
	FAUSTFLOAT fHslider2;
	float fConst2;
	float fRec0[2];
	int iRec7[2];
	FAUSTFLOAT fHslider3;
	float fTempPerm0;
	float fRec1[2];
	FAUSTFLOAT fHslider4;
	float fRec2[2];
	float fConst3;
	float fConst4;
	float fConst5;
	FAUSTFLOAT fHslider5;
	FAUSTFLOAT fHslider6;
	float fVec0[2];
	float fRec10[2];
	float fVec1[2];
	float fRec11[2];
	float fConst6;
	float fConst7;
	float fRec9[2];
	FAUSTFLOAT fHslider7;
	FAUSTFLOAT fHbargraph0;
	float fConst8;
	float fConst9;
	FAUSTFLOAT fButton0;
	float fVec2[2];
	int iRec12[2];
	FAUSTFLOAT fHslider8;
	FAUSTFLOAT fHslider9;
	float fRec13[2];
	float fVec3[2];
	float fRec8[2];
	float fConst10;
	float fTempPerm1;
	float fRec14[2];
	FAUSTFLOAT fHslider10;
	float fTempPerm2;
	float fRec15[2];
	float fConst11;
	FAUSTFLOAT fHslider11;
	FAUSTFLOAT fButton1;
	FAUSTFLOAT fHslider12;
	FAUSTFLOAT fVslider0;
	FAUSTFLOAT fVslider1;
	FAUSTFLOAT fHslider13;
	FAUSTFLOAT fHslider14;
	FAUSTFLOAT fHslider15;
	FAUSTFLOAT fHslider16;
	FAUSTFLOAT fHslider17;
	FAUSTFLOAT fHslider18;
	FAUSTFLOAT fHslider19;
	FAUSTFLOAT fHslider20;
	FAUSTFLOAT fHslider21;
	FAUSTFLOAT fHslider22;
	FAUSTFLOAT fHslider23;
	FAUSTFLOAT fHslider24;
	FAUSTFLOAT fVslider2;
	float fRec16[2];
	float fRec17[2];
	float fRec3[2];
	float fRec4[2];
	float fRec5[2];
	float fRec6[2];
	float fTempPerm3;
	float fRec18[2];
	float fConst12;
	FAUSTFLOAT fButton2;
	float fVec4[2];
	float fRec19[2];
	int iRec20[2];
	float fTempPerm4;
	float fRec21[2];
	FAUSTFLOAT fVslider3;
	float fRec27[2];
	float fRec28[2];
	float fRec22[2];
	float fRec23[2];
	float fRec24[2];
	float fRec25[2];
	float fRec26[2];
	FAUSTFLOAT fButton3;
	float fVec5[2];
	float fRec29[2];
	int iRec30[2];
	float fTempPerm5;
	float fRec31[2];
	FAUSTFLOAT fVslider4;
	float fRec37[2];
	float fRec38[2];
	float fRec32[2];
	float fRec33[2];
	float fRec34[2];
	float fRec35[2];
	float fRec36[2];
	FAUSTFLOAT fButton4;
	float fVec6[2];
	float fRec39[2];
	int iRec40[2];
	float fTempPerm6;
	float fRec41[2];
	FAUSTFLOAT fVslider5;
	FAUSTFLOAT fVslider6;
	FAUSTFLOAT fVslider7;
	float fRec47[2];
	float fRec48[2];
	float fRec42[2];
	float fRec43[2];
	float fRec44[2];
	float fRec45[2];
	float fRec46[2];
	FAUSTFLOAT fButton5;
	float fVec7[2];
	float fRec49[2];
	int iRec50[2];
	float fTempPerm7;
	float fRec51[2];
	float fRec52[2];
	FAUSTFLOAT fVslider8;
	float fRec57[2];
	float fRec58[2];
	float fRec53[2];
	float fRec54[2];
	float fRec55[2];
	float fRec56[2];
	FAUSTFLOAT fButton6;
	float fVec8[2];
	float fRec59[2];
	int iRec60[2];
	float fTempPerm8;
	float fRec61[2];
	FAUSTFLOAT fVslider9;
	float fRec67[2];
	float fRec68[2];
	float fRec62[2];
	float fRec63[2];
	float fRec64[2];
	float fRec65[2];
	float fRec66[2];
	FAUSTFLOAT fButton7;
	float fVec9[2];
	float fRec69[2];
	int iRec70[2];
	float fTempPerm9;
	float fRec71[2];
	FAUSTFLOAT fVslider10;
	FAUSTFLOAT fVslider11;
	FAUSTFLOAT fVslider12;
	float fRec77[2];
	float fRec78[2];
	float fRec72[2];
	float fRec73[2];
	float fRec74[2];
	float fRec75[2];
	float fRec76[2];
	FAUSTFLOAT fButton8;
	float fVec10[2];
	float fRec79[2];
	int iRec80[2];
	float fTempPerm10;
	float fRec81[2];
	float fRec82[2];
	FAUSTFLOAT fVslider13;
	float fRec87[2];
	float fRec88[2];
	float fRec83[2];
	float fRec84[2];
	float fRec85[2];
	float fRec86[2];
	FAUSTFLOAT fButton9;
	float fVec11[2];
	float fRec89[2];
	int iRec90[2];
	float fTempPerm11;
	float fRec91[2];
	float fRec92[2];
	FAUSTFLOAT fVslider14;
	float fRec97[2];
	float fRec98[2];
	float fRec93[2];
	float fRec94[2];
	float fRec95[2];
	float fRec96[2];
	FAUSTFLOAT fButton10;
	float fVec12[2];
	float fRec99[2];
	int iRec100[2];
	FAUSTFLOAT fHslider25;
	float fRec101[2];
	FAUSTFLOAT fHslider26;
	float fRec102[2];
	float fTempPerm12;
	float fRec103[2];
	float fRec110[2];
	FAUSTFLOAT fHslider27;
	FAUSTFLOAT fHbargraph1;
	FAUSTFLOAT fButton11;
	float fVec13[2];
	int iRec111[2];
	FAUSTFLOAT fHslider28;
	FAUSTFLOAT fHslider29;
	float fRec112[2];
	float fVec14[2];
	float fRec109[2];
	float fTempPerm13;
	float fRec113[2];
	float fTempPerm14;
	float fRec114[2];
	FAUSTFLOAT fHslider30;
	FAUSTFLOAT fVslider15;
	FAUSTFLOAT fVslider16;
	FAUSTFLOAT fVslider17;
	float fRec115[2];
	float fRec116[2];
	float fRec104[2];
	float fRec105[2];
	float fRec106[2];
	float fRec107[2];
	float fRec108[2];
	float fTempPerm15;
	float fRec117[2];
	FAUSTFLOAT fButton12;
	float fVec15[2];
	float fRec118[2];
	int iRec119[2];
	float fTempPerm16;
	float fRec120[2];
	FAUSTFLOAT fVslider18;
	float fRec126[2];
	float fRec127[2];
	float fRec121[2];
	float fRec122[2];
	float fRec123[2];
	float fRec124[2];
	float fRec125[2];
	FAUSTFLOAT fButton13;
	float fVec16[2];
	float fRec128[2];
	int iRec129[2];
	float fTempPerm17;
	float fRec130[2];
	FAUSTFLOAT fVslider19;
	float fRec136[2];
	float fRec137[2];
	float fRec131[2];
	float fRec132[2];
	float fRec133[2];
	float fRec134[2];
	float fRec135[2];
	FAUSTFLOAT fButton14;
	float fVec17[2];
	float fRec138[2];
	int iRec139[2];
	float fTempPerm18;
	float fRec140[2];
	float fRec141[2];
	float fRec142[2];
	FAUSTFLOAT fVslider20;
	FAUSTFLOAT fVslider21;
	FAUSTFLOAT fVslider22;
	float fRec146[2];
	float fRec147[2];
	float fRec143[2];
	float fRec144[2];
	float fRec145[2];
	FAUSTFLOAT fButton15;
	float fVec18[2];
	float fRec148[2];
	int iRec149[2];
	float fTempPerm19;
	float fRec150[2];
	FAUSTFLOAT fVslider23;
	float fRec156[2];
	float fRec157[2];
	float fRec151[2];
	float fRec152[2];
	float fRec153[2];
	float fRec154[2];
	float fRec155[2];
	FAUSTFLOAT fButton16;
	float fVec19[2];
	float fRec158[2];
	int iRec159[2];
	float fTempPerm20;
	float fRec160[2];
	float fRec161[2];
	float fRec162[2];
	FAUSTFLOAT fVslider24;
	float fRec166[2];
	float fRec167[2];
	float fRec163[2];
	float fRec164[2];
	float fRec165[2];
	FAUSTFLOAT fButton17;
	float fVec20[2];
	float fRec168[2];
	int iRec169[2];
	float fTempPerm21;
	float fRec170[2];
	float fRec171[2];
	FAUSTFLOAT fVslider25;
	FAUSTFLOAT fVslider26;
	FAUSTFLOAT fVslider27;
	float fRec176[2];
	float fRec177[2];
	float fRec172[2];
	float fRec173[2];
	float fRec174[2];
	float fRec175[2];
	FAUSTFLOAT fButton18;
	float fVec21[2];
	float fRec178[2];
	int iRec179[2];
	float fTempPerm22;
	float fRec180[2];
	FAUSTFLOAT fVslider28;
	float fRec186[2];
	float fRec187[2];
	float fRec181[2];
	float fRec182[2];
	float fRec183[2];
	float fRec184[2];
	float fRec185[2];
	FAUSTFLOAT fButton19;
	float fVec22[2];
	float fRec188[2];
	int iRec189[2];
	float fTempPerm23;
	float fRec190[2];
	float fRec191[2];
	FAUSTFLOAT fVslider29;
	float fRec196[2];
	float fRec197[2];
	float fRec192[2];
	float fRec193[2];
	float fRec194[2];
	float fRec195[2];
	FAUSTFLOAT fButton20;
	float fVec23[2];
	float fRec198[2];
	int iRec199[2];
	FAUSTFLOAT fHslider31;
	float fRec200[2];
	
 public:
	StockDsp() {
	}
	
	StockDsp(const StockDsp&) = default;
	
	virtual ~StockDsp() = default;
	
	StockDsp& operator=(const StockDsp&) = default;
	
	void metadata(Meta* m) { 
		m->declare("analyzers.lib/name", "Faust Analyzer Library");
		m->declare("analyzers.lib/version", "1.4.0");
		m->declare("author", "Meng Qi");
		m->declare("contributor", "Dave Seidel");
		m->declare("basics.lib/name", "Faust Basic Element Library");
		m->declare("basics.lib/sAndH:author", "Romain Michon");
		m->declare("basics.lib/version", "1.23.0");
		m->declare("compile_options", "-lang cpp -i -fpga-mem-th 4 -ct 1 -cn StockDsp -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0");
		m->declare("copyright", "(c)Meng Qi 2020");
		m->declare("date", "2020-09-30");
		m->declare("editDate", "2026-07-14");
		m->declare("envelopes.lib/ar:author", "Yann Orlarey, Stéphane Letz");
		m->declare("envelopes.lib/asr:author", "Yann Orlarey, Stéphane Letz");
		m->declare("envelopes.lib/author", "GRAME");
		m->declare("envelopes.lib/copyright", "GRAME");
		m->declare("envelopes.lib/license", "LicenseRef-LGPL-2.1-or-later-with-Faust-exception");
		m->declare("envelopes.lib/name", "Faust Envelope Library");
		m->declare("envelopes.lib/version", "1.3.0");
		m->declare("filename", "Wingie2.dsp");
		m->declare("filters.lib/dcblocker:author", "Julius O. Smith III");
		m->declare("filters.lib/dcblocker:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/dcblocker:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/lowpass0_highpass1:author", "Julius O. Smith III");
		m->declare("filters.lib/lowpass0_highpass1:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/lowpass0_highpass1:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/lowpass:author", "Julius O. Smith III");
		m->declare("filters.lib/lowpass:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/lowpass:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/name", "Faust Filters Library");
		m->declare("filters.lib/pole:author", "Julius O. Smith III");
		m->declare("filters.lib/pole:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/pole:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/tf1:author", "Julius O. Smith III");
		m->declare("filters.lib/tf1:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf1:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/tf1s:author", "Julius O. Smith III");
		m->declare("filters.lib/tf1s:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf1s:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/version", "1.9.0");
		m->declare("filters.lib/zero:author", "Julius O. Smith III");
		m->declare("filters.lib/zero:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/zero:license", "LicenseRef-STK-4.3");
		m->declare("license", "BSD");
		m->declare("maths.lib/author", "GRAME");
		m->declare("maths.lib/copyright", "GRAME");
		m->declare("maths.lib/license", "LicenseRef-LGPL-2.1-or-later-with-Faust-exception");
		m->declare("maths.lib/name", "Faust Math Library");
		m->declare("maths.lib/version", "2.9.0");
		m->declare("misceffects.lib/cubicnl:author", "Julius O. Smith III");
		m->declare("misceffects.lib/cubicnl:license", "LicenseRef-STK-4.3");
		m->declare("misceffects.lib/name", "Misc Effects Library");
		m->declare("misceffects.lib/version", "2.6.0");
		m->declare("name", "Wingie");
		m->declare("platform.lib/name", "Generic Platform Library");
		m->declare("platform.lib/version", "1.3.0");
		m->declare("signals.lib/name", "Faust Routing Library");
		m->declare("signals.lib/version", "1.7.0");
		m->declare("version", "3.1");
	}

	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	
	static void classInit(int sample_rate) {
	}
	
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(1.0f, static_cast<float>(fSampleRate)));
		fConst1 = 44.1f / fConst0;
		fConst2 = 1.0f - fConst1;
		fConst3 = 1.0f / std::tan(12566.371f / fConst0);
		fConst4 = 1.0f / (fConst3 + 1.0f);
		fConst5 = 1.0f - fConst3;
		fConst6 = std::exp(-(4e+01f / fConst0));
		fConst7 = 1.0f - fConst6;
		fConst8 = std::max<float>(1.0f, 0.002f * fConst0);
		fConst9 = 1.0f / fConst8;
		fConst10 = 1.0f / fConst0;
		fConst11 = 6.2831855f / fConst0;
		fConst12 = 1.0f / std::max<float>(1.0f, 0.25f * fConst0);
	}
	
	virtual void instanceResetUserInterface() {
		fHslider0 = static_cast<FAUSTFLOAT>(0.5f);
		fHslider1 = static_cast<FAUSTFLOAT>(0.5f);
		fHslider2 = static_cast<FAUSTFLOAT>(5.0f);
		fHslider3 = static_cast<FAUSTFLOAT>(1.0f);
		fHslider4 = static_cast<FAUSTFLOAT>(1.0f);
		fHslider5 = static_cast<FAUSTFLOAT>(0.5f);
		fHslider6 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider7 = static_cast<FAUSTFLOAT>(0.1f);
		fButton0 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider8 = static_cast<FAUSTFLOAT>(0.05f);
		fHslider9 = static_cast<FAUSTFLOAT>(0.25f);
		fHslider10 = static_cast<FAUSTFLOAT>(0.998435f);
		fHslider11 = static_cast<FAUSTFLOAT>(0.0f);
		fButton1 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider12 = static_cast<FAUSTFLOAT>(4.4e+02f);
		fVslider0 = static_cast<FAUSTFLOAT>(1.0f);
		fVslider1 = static_cast<FAUSTFLOAT>(36.0f);
		fHslider13 = static_cast<FAUSTFLOAT>(1.0f);
		fHslider14 = static_cast<FAUSTFLOAT>(1.0f);
		fHslider15 = static_cast<FAUSTFLOAT>(1.0f);
		fHslider16 = static_cast<FAUSTFLOAT>(1.0f);
		fHslider17 = static_cast<FAUSTFLOAT>(1.0f);
		fHslider18 = static_cast<FAUSTFLOAT>(1.0f);
		fHslider19 = static_cast<FAUSTFLOAT>(1.0f);
		fHslider20 = static_cast<FAUSTFLOAT>(1.0f);
		fHslider21 = static_cast<FAUSTFLOAT>(1.0f);
		fHslider22 = static_cast<FAUSTFLOAT>(1.0f);
		fHslider23 = static_cast<FAUSTFLOAT>(1.0f);
		fHslider24 = static_cast<FAUSTFLOAT>(1.0f);
		fVslider2 = static_cast<FAUSTFLOAT>(62.0f);
		fButton2 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider3 = static_cast<FAUSTFLOAT>(115.0f);
		fButton3 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider4 = static_cast<FAUSTFLOAT>(218.0f);
		fButton4 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider5 = static_cast<FAUSTFLOAT>(1.0f);
		fVslider6 = static_cast<FAUSTFLOAT>(36.0f);
		fVslider7 = static_cast<FAUSTFLOAT>(411.0f);
		fButton5 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider8 = static_cast<FAUSTFLOAT>(777.0f);
		fButton6 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider9 = static_cast<FAUSTFLOAT>(1.5e+03f);
		fButton7 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider10 = static_cast<FAUSTFLOAT>(1.0f);
		fVslider11 = static_cast<FAUSTFLOAT>(36.0f);
		fVslider12 = static_cast<FAUSTFLOAT>(2.8e+03f);
		fButton8 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider13 = static_cast<FAUSTFLOAT>(5.2e+03f);
		fButton9 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider14 = static_cast<FAUSTFLOAT>(1.1e+04f);
		fButton10 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider25 = static_cast<FAUSTFLOAT>(1.0f);
		fHslider26 = static_cast<FAUSTFLOAT>(5.0f);
		fHslider27 = static_cast<FAUSTFLOAT>(0.1f);
		fButton11 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider28 = static_cast<FAUSTFLOAT>(0.05f);
		fHslider29 = static_cast<FAUSTFLOAT>(0.25f);
		fHslider30 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider15 = static_cast<FAUSTFLOAT>(1.0f);
		fVslider16 = static_cast<FAUSTFLOAT>(36.0f);
		fVslider17 = static_cast<FAUSTFLOAT>(62.0f);
		fButton12 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider18 = static_cast<FAUSTFLOAT>(115.0f);
		fButton13 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider19 = static_cast<FAUSTFLOAT>(218.0f);
		fButton14 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider20 = static_cast<FAUSTFLOAT>(1.0f);
		fVslider21 = static_cast<FAUSTFLOAT>(36.0f);
		fVslider22 = static_cast<FAUSTFLOAT>(411.0f);
		fButton15 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider23 = static_cast<FAUSTFLOAT>(777.0f);
		fButton16 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider24 = static_cast<FAUSTFLOAT>(1.5e+03f);
		fButton17 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider25 = static_cast<FAUSTFLOAT>(1.0f);
		fVslider26 = static_cast<FAUSTFLOAT>(36.0f);
		fVslider27 = static_cast<FAUSTFLOAT>(2.8e+03f);
		fButton18 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider28 = static_cast<FAUSTFLOAT>(5.2e+03f);
		fButton19 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider29 = static_cast<FAUSTFLOAT>(1.1e+04f);
		fButton20 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider31 = static_cast<FAUSTFLOAT>(1.0f);
	}
	
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = faust_wrap_add(l0, 1)) {
			fRec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = faust_wrap_add(l1, 1)) {
			iRec7[l1] = 0;
		}
		fTempPerm0 = 0.0f;
		for (int l2 = 0; l2 < 2; l2 = faust_wrap_add(l2, 1)) {
			fRec1[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = faust_wrap_add(l3, 1)) {
			fRec2[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = faust_wrap_add(l4, 1)) {
			fVec0[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = faust_wrap_add(l5, 1)) {
			fRec10[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = faust_wrap_add(l6, 1)) {
			fVec1[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = faust_wrap_add(l7, 1)) {
			fRec11[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = faust_wrap_add(l8, 1)) {
			fRec9[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = faust_wrap_add(l9, 1)) {
			fVec2[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = faust_wrap_add(l10, 1)) {
			iRec12[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = faust_wrap_add(l11, 1)) {
			fRec13[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = faust_wrap_add(l12, 1)) {
			fVec3[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = faust_wrap_add(l13, 1)) {
			fRec8[l13] = 0.0f;
		}
		fTempPerm1 = 0.0f;
		for (int l14 = 0; l14 < 2; l14 = faust_wrap_add(l14, 1)) {
			fRec14[l14] = 0.0f;
		}
		fTempPerm2 = 0.0f;
		for (int l15 = 0; l15 < 2; l15 = faust_wrap_add(l15, 1)) {
			fRec15[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = faust_wrap_add(l16, 1)) {
			fRec16[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = faust_wrap_add(l17, 1)) {
			fRec17[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = faust_wrap_add(l18, 1)) {
			fRec3[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = faust_wrap_add(l19, 1)) {
			fRec4[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = faust_wrap_add(l20, 1)) {
			fRec5[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = faust_wrap_add(l21, 1)) {
			fRec6[l21] = 0.0f;
		}
		fTempPerm3 = 0.0f;
		for (int l22 = 0; l22 < 2; l22 = faust_wrap_add(l22, 1)) {
			fRec18[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = faust_wrap_add(l23, 1)) {
			fVec4[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = faust_wrap_add(l24, 1)) {
			fRec19[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = faust_wrap_add(l25, 1)) {
			iRec20[l25] = 0;
		}
		fTempPerm4 = 0.0f;
		for (int l26 = 0; l26 < 2; l26 = faust_wrap_add(l26, 1)) {
			fRec21[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = faust_wrap_add(l27, 1)) {
			fRec27[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = faust_wrap_add(l28, 1)) {
			fRec28[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = faust_wrap_add(l29, 1)) {
			fRec22[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = faust_wrap_add(l30, 1)) {
			fRec23[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = faust_wrap_add(l31, 1)) {
			fRec24[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = faust_wrap_add(l32, 1)) {
			fRec25[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = faust_wrap_add(l33, 1)) {
			fRec26[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = faust_wrap_add(l34, 1)) {
			fVec5[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = faust_wrap_add(l35, 1)) {
			fRec29[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = faust_wrap_add(l36, 1)) {
			iRec30[l36] = 0;
		}
		fTempPerm5 = 0.0f;
		for (int l37 = 0; l37 < 2; l37 = faust_wrap_add(l37, 1)) {
			fRec31[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = faust_wrap_add(l38, 1)) {
			fRec37[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = faust_wrap_add(l39, 1)) {
			fRec38[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = faust_wrap_add(l40, 1)) {
			fRec32[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = faust_wrap_add(l41, 1)) {
			fRec33[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = faust_wrap_add(l42, 1)) {
			fRec34[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = faust_wrap_add(l43, 1)) {
			fRec35[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = faust_wrap_add(l44, 1)) {
			fRec36[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = faust_wrap_add(l45, 1)) {
			fVec6[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = faust_wrap_add(l46, 1)) {
			fRec39[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2; l47 = faust_wrap_add(l47, 1)) {
			iRec40[l47] = 0;
		}
		fTempPerm6 = 0.0f;
		for (int l48 = 0; l48 < 2; l48 = faust_wrap_add(l48, 1)) {
			fRec41[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 2; l49 = faust_wrap_add(l49, 1)) {
			fRec47[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 2; l50 = faust_wrap_add(l50, 1)) {
			fRec48[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 2; l51 = faust_wrap_add(l51, 1)) {
			fRec42[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 2; l52 = faust_wrap_add(l52, 1)) {
			fRec43[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 2; l53 = faust_wrap_add(l53, 1)) {
			fRec44[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 2; l54 = faust_wrap_add(l54, 1)) {
			fRec45[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 2; l55 = faust_wrap_add(l55, 1)) {
			fRec46[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 2; l56 = faust_wrap_add(l56, 1)) {
			fVec7[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 2; l57 = faust_wrap_add(l57, 1)) {
			fRec49[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 2; l58 = faust_wrap_add(l58, 1)) {
			iRec50[l58] = 0;
		}
		fTempPerm7 = 0.0f;
		for (int l59 = 0; l59 < 2; l59 = faust_wrap_add(l59, 1)) {
			fRec51[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 2; l60 = faust_wrap_add(l60, 1)) {
			fRec52[l60] = 0.0f;
		}
		for (int l61 = 0; l61 < 2; l61 = faust_wrap_add(l61, 1)) {
			fRec57[l61] = 0.0f;
		}
		for (int l62 = 0; l62 < 2; l62 = faust_wrap_add(l62, 1)) {
			fRec58[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 2; l63 = faust_wrap_add(l63, 1)) {
			fRec53[l63] = 0.0f;
		}
		for (int l64 = 0; l64 < 2; l64 = faust_wrap_add(l64, 1)) {
			fRec54[l64] = 0.0f;
		}
		for (int l65 = 0; l65 < 2; l65 = faust_wrap_add(l65, 1)) {
			fRec55[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 2; l66 = faust_wrap_add(l66, 1)) {
			fRec56[l66] = 0.0f;
		}
		for (int l67 = 0; l67 < 2; l67 = faust_wrap_add(l67, 1)) {
			fVec8[l67] = 0.0f;
		}
		for (int l68 = 0; l68 < 2; l68 = faust_wrap_add(l68, 1)) {
			fRec59[l68] = 0.0f;
		}
		for (int l69 = 0; l69 < 2; l69 = faust_wrap_add(l69, 1)) {
			iRec60[l69] = 0;
		}
		fTempPerm8 = 0.0f;
		for (int l70 = 0; l70 < 2; l70 = faust_wrap_add(l70, 1)) {
			fRec61[l70] = 0.0f;
		}
		for (int l71 = 0; l71 < 2; l71 = faust_wrap_add(l71, 1)) {
			fRec67[l71] = 0.0f;
		}
		for (int l72 = 0; l72 < 2; l72 = faust_wrap_add(l72, 1)) {
			fRec68[l72] = 0.0f;
		}
		for (int l73 = 0; l73 < 2; l73 = faust_wrap_add(l73, 1)) {
			fRec62[l73] = 0.0f;
		}
		for (int l74 = 0; l74 < 2; l74 = faust_wrap_add(l74, 1)) {
			fRec63[l74] = 0.0f;
		}
		for (int l75 = 0; l75 < 2; l75 = faust_wrap_add(l75, 1)) {
			fRec64[l75] = 0.0f;
		}
		for (int l76 = 0; l76 < 2; l76 = faust_wrap_add(l76, 1)) {
			fRec65[l76] = 0.0f;
		}
		for (int l77 = 0; l77 < 2; l77 = faust_wrap_add(l77, 1)) {
			fRec66[l77] = 0.0f;
		}
		for (int l78 = 0; l78 < 2; l78 = faust_wrap_add(l78, 1)) {
			fVec9[l78] = 0.0f;
		}
		for (int l79 = 0; l79 < 2; l79 = faust_wrap_add(l79, 1)) {
			fRec69[l79] = 0.0f;
		}
		for (int l80 = 0; l80 < 2; l80 = faust_wrap_add(l80, 1)) {
			iRec70[l80] = 0;
		}
		fTempPerm9 = 0.0f;
		for (int l81 = 0; l81 < 2; l81 = faust_wrap_add(l81, 1)) {
			fRec71[l81] = 0.0f;
		}
		for (int l82 = 0; l82 < 2; l82 = faust_wrap_add(l82, 1)) {
			fRec77[l82] = 0.0f;
		}
		for (int l83 = 0; l83 < 2; l83 = faust_wrap_add(l83, 1)) {
			fRec78[l83] = 0.0f;
		}
		for (int l84 = 0; l84 < 2; l84 = faust_wrap_add(l84, 1)) {
			fRec72[l84] = 0.0f;
		}
		for (int l85 = 0; l85 < 2; l85 = faust_wrap_add(l85, 1)) {
			fRec73[l85] = 0.0f;
		}
		for (int l86 = 0; l86 < 2; l86 = faust_wrap_add(l86, 1)) {
			fRec74[l86] = 0.0f;
		}
		for (int l87 = 0; l87 < 2; l87 = faust_wrap_add(l87, 1)) {
			fRec75[l87] = 0.0f;
		}
		for (int l88 = 0; l88 < 2; l88 = faust_wrap_add(l88, 1)) {
			fRec76[l88] = 0.0f;
		}
		for (int l89 = 0; l89 < 2; l89 = faust_wrap_add(l89, 1)) {
			fVec10[l89] = 0.0f;
		}
		for (int l90 = 0; l90 < 2; l90 = faust_wrap_add(l90, 1)) {
			fRec79[l90] = 0.0f;
		}
		for (int l91 = 0; l91 < 2; l91 = faust_wrap_add(l91, 1)) {
			iRec80[l91] = 0;
		}
		fTempPerm10 = 0.0f;
		for (int l92 = 0; l92 < 2; l92 = faust_wrap_add(l92, 1)) {
			fRec81[l92] = 0.0f;
		}
		for (int l93 = 0; l93 < 2; l93 = faust_wrap_add(l93, 1)) {
			fRec82[l93] = 0.0f;
		}
		for (int l94 = 0; l94 < 2; l94 = faust_wrap_add(l94, 1)) {
			fRec87[l94] = 0.0f;
		}
		for (int l95 = 0; l95 < 2; l95 = faust_wrap_add(l95, 1)) {
			fRec88[l95] = 0.0f;
		}
		for (int l96 = 0; l96 < 2; l96 = faust_wrap_add(l96, 1)) {
			fRec83[l96] = 0.0f;
		}
		for (int l97 = 0; l97 < 2; l97 = faust_wrap_add(l97, 1)) {
			fRec84[l97] = 0.0f;
		}
		for (int l98 = 0; l98 < 2; l98 = faust_wrap_add(l98, 1)) {
			fRec85[l98] = 0.0f;
		}
		for (int l99 = 0; l99 < 2; l99 = faust_wrap_add(l99, 1)) {
			fRec86[l99] = 0.0f;
		}
		for (int l100 = 0; l100 < 2; l100 = faust_wrap_add(l100, 1)) {
			fVec11[l100] = 0.0f;
		}
		for (int l101 = 0; l101 < 2; l101 = faust_wrap_add(l101, 1)) {
			fRec89[l101] = 0.0f;
		}
		for (int l102 = 0; l102 < 2; l102 = faust_wrap_add(l102, 1)) {
			iRec90[l102] = 0;
		}
		fTempPerm11 = 0.0f;
		for (int l103 = 0; l103 < 2; l103 = faust_wrap_add(l103, 1)) {
			fRec91[l103] = 0.0f;
		}
		for (int l104 = 0; l104 < 2; l104 = faust_wrap_add(l104, 1)) {
			fRec92[l104] = 0.0f;
		}
		for (int l105 = 0; l105 < 2; l105 = faust_wrap_add(l105, 1)) {
			fRec97[l105] = 0.0f;
		}
		for (int l106 = 0; l106 < 2; l106 = faust_wrap_add(l106, 1)) {
			fRec98[l106] = 0.0f;
		}
		for (int l107 = 0; l107 < 2; l107 = faust_wrap_add(l107, 1)) {
			fRec93[l107] = 0.0f;
		}
		for (int l108 = 0; l108 < 2; l108 = faust_wrap_add(l108, 1)) {
			fRec94[l108] = 0.0f;
		}
		for (int l109 = 0; l109 < 2; l109 = faust_wrap_add(l109, 1)) {
			fRec95[l109] = 0.0f;
		}
		for (int l110 = 0; l110 < 2; l110 = faust_wrap_add(l110, 1)) {
			fRec96[l110] = 0.0f;
		}
		for (int l111 = 0; l111 < 2; l111 = faust_wrap_add(l111, 1)) {
			fVec12[l111] = 0.0f;
		}
		for (int l112 = 0; l112 < 2; l112 = faust_wrap_add(l112, 1)) {
			fRec99[l112] = 0.0f;
		}
		for (int l113 = 0; l113 < 2; l113 = faust_wrap_add(l113, 1)) {
			iRec100[l113] = 0;
		}
		for (int l114 = 0; l114 < 2; l114 = faust_wrap_add(l114, 1)) {
			fRec101[l114] = 0.0f;
		}
		for (int l115 = 0; l115 < 2; l115 = faust_wrap_add(l115, 1)) {
			fRec102[l115] = 0.0f;
		}
		fTempPerm12 = 0.0f;
		for (int l116 = 0; l116 < 2; l116 = faust_wrap_add(l116, 1)) {
			fRec103[l116] = 0.0f;
		}
		for (int l117 = 0; l117 < 2; l117 = faust_wrap_add(l117, 1)) {
			fRec110[l117] = 0.0f;
		}
		for (int l118 = 0; l118 < 2; l118 = faust_wrap_add(l118, 1)) {
			fVec13[l118] = 0.0f;
		}
		for (int l119 = 0; l119 < 2; l119 = faust_wrap_add(l119, 1)) {
			iRec111[l119] = 0;
		}
		for (int l120 = 0; l120 < 2; l120 = faust_wrap_add(l120, 1)) {
			fRec112[l120] = 0.0f;
		}
		for (int l121 = 0; l121 < 2; l121 = faust_wrap_add(l121, 1)) {
			fVec14[l121] = 0.0f;
		}
		for (int l122 = 0; l122 < 2; l122 = faust_wrap_add(l122, 1)) {
			fRec109[l122] = 0.0f;
		}
		fTempPerm13 = 0.0f;
		for (int l123 = 0; l123 < 2; l123 = faust_wrap_add(l123, 1)) {
			fRec113[l123] = 0.0f;
		}
		fTempPerm14 = 0.0f;
		for (int l124 = 0; l124 < 2; l124 = faust_wrap_add(l124, 1)) {
			fRec114[l124] = 0.0f;
		}
		for (int l125 = 0; l125 < 2; l125 = faust_wrap_add(l125, 1)) {
			fRec115[l125] = 0.0f;
		}
		for (int l126 = 0; l126 < 2; l126 = faust_wrap_add(l126, 1)) {
			fRec116[l126] = 0.0f;
		}
		for (int l127 = 0; l127 < 2; l127 = faust_wrap_add(l127, 1)) {
			fRec104[l127] = 0.0f;
		}
		for (int l128 = 0; l128 < 2; l128 = faust_wrap_add(l128, 1)) {
			fRec105[l128] = 0.0f;
		}
		for (int l129 = 0; l129 < 2; l129 = faust_wrap_add(l129, 1)) {
			fRec106[l129] = 0.0f;
		}
		for (int l130 = 0; l130 < 2; l130 = faust_wrap_add(l130, 1)) {
			fRec107[l130] = 0.0f;
		}
		for (int l131 = 0; l131 < 2; l131 = faust_wrap_add(l131, 1)) {
			fRec108[l131] = 0.0f;
		}
		fTempPerm15 = 0.0f;
		for (int l132 = 0; l132 < 2; l132 = faust_wrap_add(l132, 1)) {
			fRec117[l132] = 0.0f;
		}
		for (int l133 = 0; l133 < 2; l133 = faust_wrap_add(l133, 1)) {
			fVec15[l133] = 0.0f;
		}
		for (int l134 = 0; l134 < 2; l134 = faust_wrap_add(l134, 1)) {
			fRec118[l134] = 0.0f;
		}
		for (int l135 = 0; l135 < 2; l135 = faust_wrap_add(l135, 1)) {
			iRec119[l135] = 0;
		}
		fTempPerm16 = 0.0f;
		for (int l136 = 0; l136 < 2; l136 = faust_wrap_add(l136, 1)) {
			fRec120[l136] = 0.0f;
		}
		for (int l137 = 0; l137 < 2; l137 = faust_wrap_add(l137, 1)) {
			fRec126[l137] = 0.0f;
		}
		for (int l138 = 0; l138 < 2; l138 = faust_wrap_add(l138, 1)) {
			fRec127[l138] = 0.0f;
		}
		for (int l139 = 0; l139 < 2; l139 = faust_wrap_add(l139, 1)) {
			fRec121[l139] = 0.0f;
		}
		for (int l140 = 0; l140 < 2; l140 = faust_wrap_add(l140, 1)) {
			fRec122[l140] = 0.0f;
		}
		for (int l141 = 0; l141 < 2; l141 = faust_wrap_add(l141, 1)) {
			fRec123[l141] = 0.0f;
		}
		for (int l142 = 0; l142 < 2; l142 = faust_wrap_add(l142, 1)) {
			fRec124[l142] = 0.0f;
		}
		for (int l143 = 0; l143 < 2; l143 = faust_wrap_add(l143, 1)) {
			fRec125[l143] = 0.0f;
		}
		for (int l144 = 0; l144 < 2; l144 = faust_wrap_add(l144, 1)) {
			fVec16[l144] = 0.0f;
		}
		for (int l145 = 0; l145 < 2; l145 = faust_wrap_add(l145, 1)) {
			fRec128[l145] = 0.0f;
		}
		for (int l146 = 0; l146 < 2; l146 = faust_wrap_add(l146, 1)) {
			iRec129[l146] = 0;
		}
		fTempPerm17 = 0.0f;
		for (int l147 = 0; l147 < 2; l147 = faust_wrap_add(l147, 1)) {
			fRec130[l147] = 0.0f;
		}
		for (int l148 = 0; l148 < 2; l148 = faust_wrap_add(l148, 1)) {
			fRec136[l148] = 0.0f;
		}
		for (int l149 = 0; l149 < 2; l149 = faust_wrap_add(l149, 1)) {
			fRec137[l149] = 0.0f;
		}
		for (int l150 = 0; l150 < 2; l150 = faust_wrap_add(l150, 1)) {
			fRec131[l150] = 0.0f;
		}
		for (int l151 = 0; l151 < 2; l151 = faust_wrap_add(l151, 1)) {
			fRec132[l151] = 0.0f;
		}
		for (int l152 = 0; l152 < 2; l152 = faust_wrap_add(l152, 1)) {
			fRec133[l152] = 0.0f;
		}
		for (int l153 = 0; l153 < 2; l153 = faust_wrap_add(l153, 1)) {
			fRec134[l153] = 0.0f;
		}
		for (int l154 = 0; l154 < 2; l154 = faust_wrap_add(l154, 1)) {
			fRec135[l154] = 0.0f;
		}
		for (int l155 = 0; l155 < 2; l155 = faust_wrap_add(l155, 1)) {
			fVec17[l155] = 0.0f;
		}
		for (int l156 = 0; l156 < 2; l156 = faust_wrap_add(l156, 1)) {
			fRec138[l156] = 0.0f;
		}
		for (int l157 = 0; l157 < 2; l157 = faust_wrap_add(l157, 1)) {
			iRec139[l157] = 0;
		}
		fTempPerm18 = 0.0f;
		for (int l158 = 0; l158 < 2; l158 = faust_wrap_add(l158, 1)) {
			fRec140[l158] = 0.0f;
		}
		for (int l159 = 0; l159 < 2; l159 = faust_wrap_add(l159, 1)) {
			fRec141[l159] = 0.0f;
		}
		for (int l160 = 0; l160 < 2; l160 = faust_wrap_add(l160, 1)) {
			fRec142[l160] = 0.0f;
		}
		for (int l161 = 0; l161 < 2; l161 = faust_wrap_add(l161, 1)) {
			fRec146[l161] = 0.0f;
		}
		for (int l162 = 0; l162 < 2; l162 = faust_wrap_add(l162, 1)) {
			fRec147[l162] = 0.0f;
		}
		for (int l163 = 0; l163 < 2; l163 = faust_wrap_add(l163, 1)) {
			fRec143[l163] = 0.0f;
		}
		for (int l164 = 0; l164 < 2; l164 = faust_wrap_add(l164, 1)) {
			fRec144[l164] = 0.0f;
		}
		for (int l165 = 0; l165 < 2; l165 = faust_wrap_add(l165, 1)) {
			fRec145[l165] = 0.0f;
		}
		for (int l166 = 0; l166 < 2; l166 = faust_wrap_add(l166, 1)) {
			fVec18[l166] = 0.0f;
		}
		for (int l167 = 0; l167 < 2; l167 = faust_wrap_add(l167, 1)) {
			fRec148[l167] = 0.0f;
		}
		for (int l168 = 0; l168 < 2; l168 = faust_wrap_add(l168, 1)) {
			iRec149[l168] = 0;
		}
		fTempPerm19 = 0.0f;
		for (int l169 = 0; l169 < 2; l169 = faust_wrap_add(l169, 1)) {
			fRec150[l169] = 0.0f;
		}
		for (int l170 = 0; l170 < 2; l170 = faust_wrap_add(l170, 1)) {
			fRec156[l170] = 0.0f;
		}
		for (int l171 = 0; l171 < 2; l171 = faust_wrap_add(l171, 1)) {
			fRec157[l171] = 0.0f;
		}
		for (int l172 = 0; l172 < 2; l172 = faust_wrap_add(l172, 1)) {
			fRec151[l172] = 0.0f;
		}
		for (int l173 = 0; l173 < 2; l173 = faust_wrap_add(l173, 1)) {
			fRec152[l173] = 0.0f;
		}
		for (int l174 = 0; l174 < 2; l174 = faust_wrap_add(l174, 1)) {
			fRec153[l174] = 0.0f;
		}
		for (int l175 = 0; l175 < 2; l175 = faust_wrap_add(l175, 1)) {
			fRec154[l175] = 0.0f;
		}
		for (int l176 = 0; l176 < 2; l176 = faust_wrap_add(l176, 1)) {
			fRec155[l176] = 0.0f;
		}
		for (int l177 = 0; l177 < 2; l177 = faust_wrap_add(l177, 1)) {
			fVec19[l177] = 0.0f;
		}
		for (int l178 = 0; l178 < 2; l178 = faust_wrap_add(l178, 1)) {
			fRec158[l178] = 0.0f;
		}
		for (int l179 = 0; l179 < 2; l179 = faust_wrap_add(l179, 1)) {
			iRec159[l179] = 0;
		}
		fTempPerm20 = 0.0f;
		for (int l180 = 0; l180 < 2; l180 = faust_wrap_add(l180, 1)) {
			fRec160[l180] = 0.0f;
		}
		for (int l181 = 0; l181 < 2; l181 = faust_wrap_add(l181, 1)) {
			fRec161[l181] = 0.0f;
		}
		for (int l182 = 0; l182 < 2; l182 = faust_wrap_add(l182, 1)) {
			fRec162[l182] = 0.0f;
		}
		for (int l183 = 0; l183 < 2; l183 = faust_wrap_add(l183, 1)) {
			fRec166[l183] = 0.0f;
		}
		for (int l184 = 0; l184 < 2; l184 = faust_wrap_add(l184, 1)) {
			fRec167[l184] = 0.0f;
		}
		for (int l185 = 0; l185 < 2; l185 = faust_wrap_add(l185, 1)) {
			fRec163[l185] = 0.0f;
		}
		for (int l186 = 0; l186 < 2; l186 = faust_wrap_add(l186, 1)) {
			fRec164[l186] = 0.0f;
		}
		for (int l187 = 0; l187 < 2; l187 = faust_wrap_add(l187, 1)) {
			fRec165[l187] = 0.0f;
		}
		for (int l188 = 0; l188 < 2; l188 = faust_wrap_add(l188, 1)) {
			fVec20[l188] = 0.0f;
		}
		for (int l189 = 0; l189 < 2; l189 = faust_wrap_add(l189, 1)) {
			fRec168[l189] = 0.0f;
		}
		for (int l190 = 0; l190 < 2; l190 = faust_wrap_add(l190, 1)) {
			iRec169[l190] = 0;
		}
		fTempPerm21 = 0.0f;
		for (int l191 = 0; l191 < 2; l191 = faust_wrap_add(l191, 1)) {
			fRec170[l191] = 0.0f;
		}
		for (int l192 = 0; l192 < 2; l192 = faust_wrap_add(l192, 1)) {
			fRec171[l192] = 0.0f;
		}
		for (int l193 = 0; l193 < 2; l193 = faust_wrap_add(l193, 1)) {
			fRec176[l193] = 0.0f;
		}
		for (int l194 = 0; l194 < 2; l194 = faust_wrap_add(l194, 1)) {
			fRec177[l194] = 0.0f;
		}
		for (int l195 = 0; l195 < 2; l195 = faust_wrap_add(l195, 1)) {
			fRec172[l195] = 0.0f;
		}
		for (int l196 = 0; l196 < 2; l196 = faust_wrap_add(l196, 1)) {
			fRec173[l196] = 0.0f;
		}
		for (int l197 = 0; l197 < 2; l197 = faust_wrap_add(l197, 1)) {
			fRec174[l197] = 0.0f;
		}
		for (int l198 = 0; l198 < 2; l198 = faust_wrap_add(l198, 1)) {
			fRec175[l198] = 0.0f;
		}
		for (int l199 = 0; l199 < 2; l199 = faust_wrap_add(l199, 1)) {
			fVec21[l199] = 0.0f;
		}
		for (int l200 = 0; l200 < 2; l200 = faust_wrap_add(l200, 1)) {
			fRec178[l200] = 0.0f;
		}
		for (int l201 = 0; l201 < 2; l201 = faust_wrap_add(l201, 1)) {
			iRec179[l201] = 0;
		}
		fTempPerm22 = 0.0f;
		for (int l202 = 0; l202 < 2; l202 = faust_wrap_add(l202, 1)) {
			fRec180[l202] = 0.0f;
		}
		for (int l203 = 0; l203 < 2; l203 = faust_wrap_add(l203, 1)) {
			fRec186[l203] = 0.0f;
		}
		for (int l204 = 0; l204 < 2; l204 = faust_wrap_add(l204, 1)) {
			fRec187[l204] = 0.0f;
		}
		for (int l205 = 0; l205 < 2; l205 = faust_wrap_add(l205, 1)) {
			fRec181[l205] = 0.0f;
		}
		for (int l206 = 0; l206 < 2; l206 = faust_wrap_add(l206, 1)) {
			fRec182[l206] = 0.0f;
		}
		for (int l207 = 0; l207 < 2; l207 = faust_wrap_add(l207, 1)) {
			fRec183[l207] = 0.0f;
		}
		for (int l208 = 0; l208 < 2; l208 = faust_wrap_add(l208, 1)) {
			fRec184[l208] = 0.0f;
		}
		for (int l209 = 0; l209 < 2; l209 = faust_wrap_add(l209, 1)) {
			fRec185[l209] = 0.0f;
		}
		for (int l210 = 0; l210 < 2; l210 = faust_wrap_add(l210, 1)) {
			fVec22[l210] = 0.0f;
		}
		for (int l211 = 0; l211 < 2; l211 = faust_wrap_add(l211, 1)) {
			fRec188[l211] = 0.0f;
		}
		for (int l212 = 0; l212 < 2; l212 = faust_wrap_add(l212, 1)) {
			iRec189[l212] = 0;
		}
		fTempPerm23 = 0.0f;
		for (int l213 = 0; l213 < 2; l213 = faust_wrap_add(l213, 1)) {
			fRec190[l213] = 0.0f;
		}
		for (int l214 = 0; l214 < 2; l214 = faust_wrap_add(l214, 1)) {
			fRec191[l214] = 0.0f;
		}
		for (int l215 = 0; l215 < 2; l215 = faust_wrap_add(l215, 1)) {
			fRec196[l215] = 0.0f;
		}
		for (int l216 = 0; l216 < 2; l216 = faust_wrap_add(l216, 1)) {
			fRec197[l216] = 0.0f;
		}
		for (int l217 = 0; l217 < 2; l217 = faust_wrap_add(l217, 1)) {
			fRec192[l217] = 0.0f;
		}
		for (int l218 = 0; l218 < 2; l218 = faust_wrap_add(l218, 1)) {
			fRec193[l218] = 0.0f;
		}
		for (int l219 = 0; l219 < 2; l219 = faust_wrap_add(l219, 1)) {
			fRec194[l219] = 0.0f;
		}
		for (int l220 = 0; l220 < 2; l220 = faust_wrap_add(l220, 1)) {
			fRec195[l220] = 0.0f;
		}
		for (int l221 = 0; l221 < 2; l221 = faust_wrap_add(l221, 1)) {
			fVec23[l221] = 0.0f;
		}
		for (int l222 = 0; l222 < 2; l222 = faust_wrap_add(l222, 1)) {
			fRec198[l222] = 0.0f;
		}
		for (int l223 = 0; l223 < 2; l223 = faust_wrap_add(l223, 1)) {
			iRec199[l223] = 0;
		}
		for (int l224 = 0; l224 < 2; l224 = faust_wrap_add(l224, 1)) {
			fRec200[l224] = 0.0f;
		}
	}
	
	virtual void init(int sample_rate) {
		classInit(sample_rate);
		instanceInit(sample_rate);
	}
	
	virtual void instanceInit(int sample_rate) {
		instanceConstants(sample_rate);
		instanceResetUserInterface();
		instanceClear();
	}
	
	virtual StockDsp* clone() {
		return new StockDsp(*this);
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("Wingie");
		ui_interface->addHorizontalSlider("a3_freq", &fHslider12, FAUSTFLOAT(4.4e+02f), FAUSTFLOAT(3e+02f), FAUSTFLOAT(6e+02f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("alt_tuning_ratio_0", &fHslider13, FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("alt_tuning_ratio_1", &fHslider14, FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("alt_tuning_ratio_10", &fHslider23, FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("alt_tuning_ratio_11", &fHslider24, FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("alt_tuning_ratio_2", &fHslider15, FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("alt_tuning_ratio_3", &fHslider16, FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("alt_tuning_ratio_4", &fHslider17, FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("alt_tuning_ratio_5", &fHslider18, FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("alt_tuning_ratio_6", &fHslider19, FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("alt_tuning_ratio_7", &fHslider20, FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("alt_tuning_ratio_8", &fHslider21, FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("alt_tuning_ratio_9", &fHslider22, FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("anti_feedback_enabled", &fHslider4, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("anti_feedback_energy_limit", &fHslider3, FAUSTFLOAT(1.0f), FAUSTFLOAT(1e-06f), FAUSTFLOAT(65536.0f), FAUSTFLOAT(1e-06f));
		ui_interface->addHorizontalSlider("anti_feedback_rho_guard", &fHslider10, FAUSTFLOAT(0.998435f), FAUSTFLOAT(0.001f), FAUSTFLOAT(0.999999f), FAUSTFLOAT(1e-06f));
		ui_interface->openHorizontalBox("left");
		ui_interface->addVerticalSlider("cave_freq_0", &fVslider2, FAUSTFLOAT(62.0f), FAUSTFLOAT(5e+01f), FAUSTFLOAT(1.6e+04f), FAUSTFLOAT(1.0f));
		ui_interface->addVerticalSlider("cave_freq_1", &fVslider3, FAUSTFLOAT(115.0f), FAUSTFLOAT(5e+01f), FAUSTFLOAT(1.6e+04f), FAUSTFLOAT(1.0f));
		ui_interface->addVerticalSlider("cave_freq_2", &fVslider4, FAUSTFLOAT(218.0f), FAUSTFLOAT(5e+01f), FAUSTFLOAT(1.6e+04f), FAUSTFLOAT(1.0f));
		ui_interface->addVerticalSlider("cave_freq_3", &fVslider7, FAUSTFLOAT(411.0f), FAUSTFLOAT(5e+01f), FAUSTFLOAT(1.6e+04f), FAUSTFLOAT(1.0f));
		ui_interface->addVerticalSlider("cave_freq_4", &fVslider8, FAUSTFLOAT(777.0f), FAUSTFLOAT(5e+01f), FAUSTFLOAT(1.6e+04f), FAUSTFLOAT(1.0f));
		ui_interface->addVerticalSlider("cave_freq_5", &fVslider9, FAUSTFLOAT(1.5e+03f), FAUSTFLOAT(5e+01f), FAUSTFLOAT(1.6e+04f), FAUSTFLOAT(1.0f));
		ui_interface->addVerticalSlider("cave_freq_6", &fVslider12, FAUSTFLOAT(2.8e+03f), FAUSTFLOAT(5e+01f), FAUSTFLOAT(1.6e+04f), FAUSTFLOAT(1.0f));
		ui_interface->addVerticalSlider("cave_freq_7", &fVslider13, FAUSTFLOAT(5.2e+03f), FAUSTFLOAT(5e+01f), FAUSTFLOAT(1.6e+04f), FAUSTFLOAT(1.0f));
		ui_interface->addVerticalSlider("cave_freq_8", &fVslider14, FAUSTFLOAT(1.1e+04f), FAUSTFLOAT(5e+01f), FAUSTFLOAT(1.6e+04f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("decay", &fHslider2, FAUSTFLOAT(5.0f), FAUSTFLOAT(0.1f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("env_mode_change_decay", &fHslider8, FAUSTFLOAT(0.05f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("mode0", &fHslider11, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->addButton("mode_changed", &fButton0);
		ui_interface->addButton("mute_0", &fButton2);
		ui_interface->addButton("mute_1", &fButton3);
		ui_interface->addButton("mute_2", &fButton4);
		ui_interface->addButton("mute_3", &fButton5);
		ui_interface->addButton("mute_4", &fButton6);
		ui_interface->addButton("mute_5", &fButton7);
		ui_interface->addButton("mute_6", &fButton8);
		ui_interface->addButton("mute_7", &fButton9);
		ui_interface->addButton("mute_8", &fButton10);
		ui_interface->addVerticalSlider("poly_note_0", &fVslider1, FAUSTFLOAT(36.0f), FAUSTFLOAT(24.0f), FAUSTFLOAT(96.0f), FAUSTFLOAT(1.0f));
		ui_interface->addVerticalSlider("poly_note_1", &fVslider6, FAUSTFLOAT(36.0f), FAUSTFLOAT(24.0f), FAUSTFLOAT(96.0f), FAUSTFLOAT(1.0f));
		ui_interface->addVerticalSlider("poly_note_2", &fVslider11, FAUSTFLOAT(36.0f), FAUSTFLOAT(24.0f), FAUSTFLOAT(96.0f), FAUSTFLOAT(1.0f));
		ui_interface->addVerticalSlider("poly_pitch_ratio_0", &fVslider0, FAUSTFLOAT(1.0f), FAUSTFLOAT(7.6293945e-06f), FAUSTFLOAT(131072.0f), FAUSTFLOAT(1e-06f));
		ui_interface->addVerticalSlider("poly_pitch_ratio_1", &fVslider5, FAUSTFLOAT(1.0f), FAUSTFLOAT(7.6293945e-06f), FAUSTFLOAT(131072.0f), FAUSTFLOAT(1e-06f));
		ui_interface->addVerticalSlider("poly_pitch_ratio_2", &fVslider10, FAUSTFLOAT(1.0f), FAUSTFLOAT(7.6293945e-06f), FAUSTFLOAT(131072.0f), FAUSTFLOAT(1e-06f));
		ui_interface->addHorizontalSlider("volume0", &fHslider9, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->addHorizontalSlider("left_thresh", &fHslider7, FAUSTFLOAT(0.1f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalBargraph("left_trig", &fHbargraph0, FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("line_mono", &fHslider6, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("mix0", &fHslider25, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("mix1", &fHslider31, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("post_clip_gain", &fHslider0, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("pre_clip_gain", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("resonator_input_gain", &fHslider5, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->openHorizontalBox("right");
		ui_interface->addVerticalSlider("cave_freq_0", &fVslider17, FAUSTFLOAT(62.0f), FAUSTFLOAT(5e+01f), FAUSTFLOAT(1.6e+04f), FAUSTFLOAT(1.0f));
		ui_interface->addVerticalSlider("cave_freq_1", &fVslider18, FAUSTFLOAT(115.0f), FAUSTFLOAT(5e+01f), FAUSTFLOAT(1.6e+04f), FAUSTFLOAT(1.0f));
		ui_interface->addVerticalSlider("cave_freq_2", &fVslider19, FAUSTFLOAT(218.0f), FAUSTFLOAT(5e+01f), FAUSTFLOAT(1.6e+04f), FAUSTFLOAT(1.0f));
		ui_interface->addVerticalSlider("cave_freq_3", &fVslider22, FAUSTFLOAT(411.0f), FAUSTFLOAT(5e+01f), FAUSTFLOAT(1.6e+04f), FAUSTFLOAT(1.0f));
		ui_interface->addVerticalSlider("cave_freq_4", &fVslider23, FAUSTFLOAT(777.0f), FAUSTFLOAT(5e+01f), FAUSTFLOAT(1.6e+04f), FAUSTFLOAT(1.0f));
		ui_interface->addVerticalSlider("cave_freq_5", &fVslider24, FAUSTFLOAT(1.5e+03f), FAUSTFLOAT(5e+01f), FAUSTFLOAT(1.6e+04f), FAUSTFLOAT(1.0f));
		ui_interface->addVerticalSlider("cave_freq_6", &fVslider27, FAUSTFLOAT(2.8e+03f), FAUSTFLOAT(5e+01f), FAUSTFLOAT(1.6e+04f), FAUSTFLOAT(1.0f));
		ui_interface->addVerticalSlider("cave_freq_7", &fVslider28, FAUSTFLOAT(5.2e+03f), FAUSTFLOAT(5e+01f), FAUSTFLOAT(1.6e+04f), FAUSTFLOAT(1.0f));
		ui_interface->addVerticalSlider("cave_freq_8", &fVslider29, FAUSTFLOAT(1.1e+04f), FAUSTFLOAT(5e+01f), FAUSTFLOAT(1.6e+04f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("decay", &fHslider26, FAUSTFLOAT(5.0f), FAUSTFLOAT(0.1f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("env_mode_change_decay", &fHslider28, FAUSTFLOAT(0.05f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("mode1", &fHslider30, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->addButton("mode_changed", &fButton11);
		ui_interface->addButton("mute_0", &fButton12);
		ui_interface->addButton("mute_1", &fButton13);
		ui_interface->addButton("mute_2", &fButton14);
		ui_interface->addButton("mute_3", &fButton15);
		ui_interface->addButton("mute_4", &fButton16);
		ui_interface->addButton("mute_5", &fButton17);
		ui_interface->addButton("mute_6", &fButton18);
		ui_interface->addButton("mute_7", &fButton19);
		ui_interface->addButton("mute_8", &fButton20);
		ui_interface->addVerticalSlider("poly_note_0", &fVslider16, FAUSTFLOAT(36.0f), FAUSTFLOAT(24.0f), FAUSTFLOAT(96.0f), FAUSTFLOAT(1.0f));
		ui_interface->addVerticalSlider("poly_note_1", &fVslider21, FAUSTFLOAT(36.0f), FAUSTFLOAT(24.0f), FAUSTFLOAT(96.0f), FAUSTFLOAT(1.0f));
		ui_interface->addVerticalSlider("poly_note_2", &fVslider26, FAUSTFLOAT(36.0f), FAUSTFLOAT(24.0f), FAUSTFLOAT(96.0f), FAUSTFLOAT(1.0f));
		ui_interface->addVerticalSlider("poly_pitch_ratio_0", &fVslider15, FAUSTFLOAT(1.0f), FAUSTFLOAT(7.6293945e-06f), FAUSTFLOAT(131072.0f), FAUSTFLOAT(1e-06f));
		ui_interface->addVerticalSlider("poly_pitch_ratio_1", &fVslider20, FAUSTFLOAT(1.0f), FAUSTFLOAT(7.6293945e-06f), FAUSTFLOAT(131072.0f), FAUSTFLOAT(1e-06f));
		ui_interface->addVerticalSlider("poly_pitch_ratio_2", &fVslider25, FAUSTFLOAT(1.0f), FAUSTFLOAT(7.6293945e-06f), FAUSTFLOAT(131072.0f), FAUSTFLOAT(1e-06f));
		ui_interface->addHorizontalSlider("volume1", &fHslider29, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->addHorizontalSlider("right_thresh", &fHslider27, FAUSTFLOAT(0.1f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalBargraph("right_trig", &fHbargraph1, FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f));
		ui_interface->addButton("use_alt_tuning", &fButton1);
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = StockDsp_faustpower2_f(static_cast<float>(fHslider0));
		float fSlow1 = 1.0471286f * StockDsp_faustpower2_f(static_cast<float>(fHslider1));
		float fSlow2 = fConst1 * static_cast<float>(fHslider2);
		float fSlow3 = 1.0f / static_cast<float>(fHslider3);
		float fTemp2 = fTempPerm0;
		int iSlow4 = static_cast<float>(fHslider4) > 0.0f;
		float fSlow5 = StockDsp_faustpower2_f(static_cast<float>(fHslider5));
		float fSlow6 = static_cast<float>(fHslider6);
		float fSlow7 = 1.0f - fSlow6;
		float fSlow8 = 0.5f * fSlow6;
		float fSlow9 = static_cast<float>(fHslider7);
		float fSlow10 = static_cast<float>(fButton0);
		float fSlow11 = 1.0f / std::max<float>(1.0f, fConst0 * static_cast<float>(fHslider8));
		float fSlow12 = fConst1 * StockDsp_faustpower2_f(static_cast<float>(fHslider9));
		float fTemp12 = fTempPerm1;
		float fSlow13 = static_cast<float>(fHslider10);
		float fTemp13 = fTempPerm2;
		int iSlow14 = static_cast<float>(fHslider11) >= 1.0f;
		int iSlow15 = static_cast<float>(fButton1) >= 1.0f;
		float fSlow16 = static_cast<float>(fHslider12);
		float fSlow17 = fSlow16 * static_cast<float>(fVslider0);
		float fSlow18 = static_cast<float>(fVslider1);
		float fSlow19 = fSlow17 * std::pow(2.0f, 0.083333336f * (fSlow18 + -69.0f));
		float fSlow20 = std::fmod(fSlow18, 12.0f);
		float fSlow21 = static_cast<float>(fHslider13);
		float fSlow22 = static_cast<float>(fHslider14);
		float fSlow23 = static_cast<float>(fHslider15);
		float fSlow24 = static_cast<float>(fHslider16);
		float fSlow25 = static_cast<float>(fHslider17);
		float fSlow26 = static_cast<float>(fHslider18);
		float fSlow27 = static_cast<float>(fHslider19);
		float fSlow28 = static_cast<float>(fHslider20);
		float fSlow29 = static_cast<float>(fHslider21);
		float fSlow30 = static_cast<float>(fHslider22);
		float fSlow31 = static_cast<float>(fHslider23);
		float fSlow32 = static_cast<float>(fHslider24);
		float fSlow33 = fSlow17 * ((fSlow20 >= 6.0f) ? ((fSlow20 >= 9.0f) ? ((fSlow20 >= 11.0f) ? fSlow32 : ((fSlow20 >= 1e+01f) ? fSlow31 : fSlow30)) : ((fSlow20 >= 8.0f) ? fSlow29 : ((fSlow20 >= 7.0f) ? fSlow28 : fSlow27))) : ((fSlow20 >= 3.0f) ? ((fSlow20 >= 5.0f) ? fSlow26 : ((fSlow20 >= 4.0f) ? fSlow25 : fSlow24)) : ((fSlow20 >= 2.0f) ? fSlow23 : ((fSlow20 >= 1.0f) ? fSlow22 : fSlow21)))) * std::pow(2.0f, 0.083333336f * (fSlow18 + (-69.0f - fSlow20)));
		float fSlow34 = fConst11 * std::max<float>(16.0f, std::min<float>(((iSlow14) ? static_cast<float>(fVslider2) : ((iSlow15) ? fSlow33 : fSlow19)), 1.6e+04f));
		float fSlow35 = std::cos(fSlow34);
		float fSlow36 = std::sin(fSlow34);
		float fTemp18 = fTempPerm3;
		float fSlow37 = static_cast<float>(fButton2);
		int iSlow38 = fSlow37 == 0.0f;
		float fTemp19 = fTempPerm4;
		float fSlow39 = fConst11 * std::max<float>(16.0f, std::min<float>(((iSlow14) ? static_cast<float>(fVslider3) : ((iSlow15) ? 2.0f * fSlow33 : 2.0f * fSlow19)), 1.6e+04f));
		float fSlow40 = std::sin(fSlow39);
		float fSlow41 = std::cos(fSlow39);
		float fSlow42 = static_cast<float>(fButton3);
		int iSlow43 = fSlow42 == 0.0f;
		float fTemp25 = fTempPerm5;
		float fSlow44 = fConst11 * std::max<float>(16.0f, std::min<float>(((iSlow14) ? static_cast<float>(fVslider4) : ((iSlow15) ? 3.0f * fSlow33 : 3.0f * fSlow19)), 1.6e+04f));
		float fSlow45 = std::sin(fSlow44);
		float fSlow46 = std::cos(fSlow44);
		float fSlow47 = static_cast<float>(fButton4);
		int iSlow48 = fSlow47 == 0.0f;
		float fTemp31 = fTempPerm6;
		float fSlow49 = fSlow16 * static_cast<float>(fVslider5);
		float fSlow50 = static_cast<float>(fVslider6);
		float fSlow51 = fSlow49 * std::pow(2.0f, 0.083333336f * (fSlow50 + -69.0f));
		float fSlow52 = std::fmod(fSlow50, 12.0f);
		float fSlow53 = fSlow49 * ((fSlow52 >= 6.0f) ? ((fSlow52 >= 9.0f) ? ((fSlow52 >= 11.0f) ? fSlow32 : ((fSlow52 >= 1e+01f) ? fSlow31 : fSlow30)) : ((fSlow52 >= 8.0f) ? fSlow29 : ((fSlow52 >= 7.0f) ? fSlow28 : fSlow27))) : ((fSlow52 >= 3.0f) ? ((fSlow52 >= 5.0f) ? fSlow26 : ((fSlow52 >= 4.0f) ? fSlow25 : fSlow24)) : ((fSlow52 >= 2.0f) ? fSlow23 : ((fSlow52 >= 1.0f) ? fSlow22 : fSlow21)))) * std::pow(2.0f, 0.083333336f * (fSlow50 + (-69.0f - fSlow52)));
		float fSlow54 = fConst11 * std::max<float>(16.0f, std::min<float>(((iSlow14) ? static_cast<float>(fVslider7) : ((iSlow15) ? fSlow53 : fSlow51)), 1.6e+04f));
		float fSlow55 = std::cos(fSlow54);
		float fSlow56 = std::sin(fSlow54);
		float fSlow57 = static_cast<float>(fButton5);
		int iSlow58 = fSlow57 == 0.0f;
		float fTemp37 = fTempPerm7;
		float fSlow59 = fConst11 * std::max<float>(16.0f, std::min<float>(((iSlow14) ? static_cast<float>(fVslider8) : ((iSlow15) ? 2.0f * fSlow53 : 2.0f * fSlow51)), 1.6e+04f));
		float fSlow60 = std::sin(fSlow59);
		float fSlow61 = std::cos(fSlow59);
		float fSlow62 = static_cast<float>(fButton6);
		int iSlow63 = fSlow62 == 0.0f;
		float fTemp43 = fTempPerm8;
		float fSlow64 = fConst11 * std::max<float>(16.0f, std::min<float>(((iSlow14) ? static_cast<float>(fVslider9) : ((iSlow15) ? 3.0f * fSlow53 : 3.0f * fSlow51)), 1.6e+04f));
		float fSlow65 = std::cos(fSlow64);
		float fSlow66 = std::sin(fSlow64);
		float fSlow67 = static_cast<float>(fButton7);
		int iSlow68 = fSlow67 == 0.0f;
		float fTemp49 = fTempPerm9;
		float fSlow69 = fSlow16 * static_cast<float>(fVslider10);
		float fSlow70 = static_cast<float>(fVslider11);
		float fSlow71 = fSlow69 * std::pow(2.0f, 0.083333336f * (fSlow70 + -69.0f));
		float fSlow72 = std::fmod(fSlow70, 12.0f);
		float fSlow73 = fSlow69 * ((fSlow72 >= 6.0f) ? ((fSlow72 >= 9.0f) ? ((fSlow72 >= 11.0f) ? fSlow32 : ((fSlow72 >= 1e+01f) ? fSlow31 : fSlow30)) : ((fSlow72 >= 8.0f) ? fSlow29 : ((fSlow72 >= 7.0f) ? fSlow28 : fSlow27))) : ((fSlow72 >= 3.0f) ? ((fSlow72 >= 5.0f) ? fSlow26 : ((fSlow72 >= 4.0f) ? fSlow25 : fSlow24)) : ((fSlow72 >= 2.0f) ? fSlow23 : ((fSlow72 >= 1.0f) ? fSlow22 : fSlow21)))) * std::pow(2.0f, 0.083333336f * (fSlow70 + (-69.0f - fSlow72)));
		float fSlow74 = fConst11 * std::max<float>(16.0f, std::min<float>(((iSlow14) ? static_cast<float>(fVslider12) : ((iSlow15) ? fSlow73 : fSlow71)), 1.6e+04f));
		float fSlow75 = std::sin(fSlow74);
		float fSlow76 = std::cos(fSlow74);
		float fSlow77 = static_cast<float>(fButton8);
		int iSlow78 = fSlow77 == 0.0f;
		float fTemp55 = fTempPerm10;
		float fSlow79 = fConst11 * std::max<float>(16.0f, std::min<float>(((iSlow14) ? static_cast<float>(fVslider13) : ((iSlow15) ? 2.0f * fSlow73 : 2.0f * fSlow71)), 1.6e+04f));
		float fSlow80 = std::sin(fSlow79);
		float fSlow81 = std::cos(fSlow79);
		float fSlow82 = static_cast<float>(fButton9);
		int iSlow83 = fSlow82 == 0.0f;
		float fTemp61 = fTempPerm11;
		float fSlow84 = fConst11 * std::max<float>(16.0f, std::min<float>(((iSlow14) ? static_cast<float>(fVslider14) : ((iSlow15) ? 3.0f * fSlow73 : 3.0f * fSlow71)), 1.6e+04f));
		float fSlow85 = std::sin(fSlow84);
		float fSlow86 = std::cos(fSlow84);
		float fSlow87 = static_cast<float>(fButton10);
		int iSlow88 = fSlow87 == 0.0f;
		float fSlow89 = fConst1 * static_cast<float>(fHslider25);
		float fSlow90 = fConst1 * static_cast<float>(fHslider26);
		float fTemp68 = fTempPerm12;
		float fSlow91 = static_cast<float>(fHslider27);
		float fSlow92 = static_cast<float>(fButton11);
		float fSlow93 = 1.0f / std::max<float>(1.0f, fConst0 * static_cast<float>(fHslider28));
		float fSlow94 = fConst1 * StockDsp_faustpower2_f(static_cast<float>(fHslider29));
		float fTemp75 = fTempPerm13;
		float fTemp76 = fTempPerm14;
		int iSlow95 = static_cast<float>(fHslider30) >= 1.0f;
		float fSlow96 = fSlow16 * static_cast<float>(fVslider15);
		float fSlow97 = static_cast<float>(fVslider16);
		float fSlow98 = fSlow96 * std::pow(2.0f, 0.083333336f * (fSlow97 + -69.0f));
		float fSlow99 = std::fmod(fSlow97, 12.0f);
		float fSlow100 = fSlow96 * ((fSlow99 >= 6.0f) ? ((fSlow99 >= 9.0f) ? ((fSlow99 >= 11.0f) ? fSlow32 : ((fSlow99 >= 1e+01f) ? fSlow31 : fSlow30)) : ((fSlow99 >= 8.0f) ? fSlow29 : ((fSlow99 >= 7.0f) ? fSlow28 : fSlow27))) : ((fSlow99 >= 3.0f) ? ((fSlow99 >= 5.0f) ? fSlow26 : ((fSlow99 >= 4.0f) ? fSlow25 : fSlow24)) : ((fSlow99 >= 2.0f) ? fSlow23 : ((fSlow99 >= 1.0f) ? fSlow22 : fSlow21)))) * std::pow(2.0f, 0.083333336f * (fSlow97 + (-69.0f - fSlow99)));
		float fSlow101 = fConst11 * std::max<float>(16.0f, std::min<float>(((iSlow95) ? static_cast<float>(fVslider17) : ((iSlow15) ? fSlow100 : fSlow98)), 1.6e+04f));
		float fSlow102 = std::cos(fSlow101);
		float fSlow103 = std::sin(fSlow101);
		float fTemp81 = fTempPerm15;
		float fSlow104 = static_cast<float>(fButton12);
		int iSlow105 = fSlow104 == 0.0f;
		float fTemp82 = fTempPerm16;
		float fSlow106 = fConst11 * std::max<float>(16.0f, std::min<float>(((iSlow95) ? static_cast<float>(fVslider18) : ((iSlow15) ? 2.0f * fSlow100 : 2.0f * fSlow98)), 1.6e+04f));
		float fSlow107 = std::cos(fSlow106);
		float fSlow108 = std::sin(fSlow106);
		float fSlow109 = static_cast<float>(fButton13);
		int iSlow110 = fSlow109 == 0.0f;
		float fTemp88 = fTempPerm17;
		float fSlow111 = fConst11 * std::max<float>(16.0f, std::min<float>(((iSlow95) ? static_cast<float>(fVslider19) : ((iSlow15) ? 3.0f * fSlow100 : 3.0f * fSlow98)), 1.6e+04f));
		float fSlow112 = std::cos(fSlow111);
		float fSlow113 = std::sin(fSlow111);
		float fSlow114 = static_cast<float>(fButton14);
		int iSlow115 = fSlow114 == 0.0f;
		float fTemp94 = fTempPerm18;
		float fSlow116 = fSlow16 * static_cast<float>(fVslider20);
		float fSlow117 = static_cast<float>(fVslider21);
		float fSlow118 = fSlow116 * std::pow(2.0f, 0.083333336f * (fSlow117 + -69.0f));
		float fSlow119 = std::fmod(fSlow117, 12.0f);
		float fSlow120 = fSlow116 * ((fSlow119 >= 6.0f) ? ((fSlow119 >= 9.0f) ? ((fSlow119 >= 11.0f) ? fSlow32 : ((fSlow119 >= 1e+01f) ? fSlow31 : fSlow30)) : ((fSlow119 >= 8.0f) ? fSlow29 : ((fSlow119 >= 7.0f) ? fSlow28 : fSlow27))) : ((fSlow119 >= 3.0f) ? ((fSlow119 >= 5.0f) ? fSlow26 : ((fSlow119 >= 4.0f) ? fSlow25 : fSlow24)) : ((fSlow119 >= 2.0f) ? fSlow23 : ((fSlow119 >= 1.0f) ? fSlow22 : fSlow21)))) * std::pow(2.0f, 0.083333336f * (fSlow117 + (-69.0f - fSlow119)));
		float fSlow121 = fConst11 * std::max<float>(16.0f, std::min<float>(((iSlow95) ? static_cast<float>(fVslider22) : ((iSlow15) ? fSlow120 : fSlow118)), 1.6e+04f));
		float fSlow122 = std::sin(fSlow121);
		float fSlow123 = std::cos(fSlow121);
		float fSlow124 = static_cast<float>(fButton15);
		int iSlow125 = fSlow124 == 0.0f;
		float fTemp100 = fTempPerm19;
		float fSlow126 = fConst11 * std::max<float>(16.0f, std::min<float>(((iSlow95) ? static_cast<float>(fVslider23) : ((iSlow15) ? 2.0f * fSlow120 : 2.0f * fSlow118)), 1.6e+04f));
		float fSlow127 = std::cos(fSlow126);
		float fSlow128 = std::sin(fSlow126);
		float fSlow129 = static_cast<float>(fButton16);
		int iSlow130 = fSlow129 == 0.0f;
		float fTemp106 = fTempPerm20;
		float fSlow131 = fConst11 * std::max<float>(16.0f, std::min<float>(((iSlow95) ? static_cast<float>(fVslider24) : ((iSlow15) ? 3.0f * fSlow120 : 3.0f * fSlow118)), 1.6e+04f));
		float fSlow132 = std::sin(fSlow131);
		float fSlow133 = std::cos(fSlow131);
		float fSlow134 = static_cast<float>(fButton17);
		int iSlow135 = fSlow134 == 0.0f;
		float fTemp112 = fTempPerm21;
		float fSlow136 = fSlow16 * static_cast<float>(fVslider25);
		float fSlow137 = static_cast<float>(fVslider26);
		float fSlow138 = fSlow136 * std::pow(2.0f, 0.083333336f * (fSlow137 + -69.0f));
		float fSlow139 = std::fmod(fSlow137, 12.0f);
		float fSlow140 = fSlow136 * ((fSlow139 >= 6.0f) ? ((fSlow139 >= 9.0f) ? ((fSlow139 >= 11.0f) ? fSlow32 : ((fSlow139 >= 1e+01f) ? fSlow31 : fSlow30)) : ((fSlow139 >= 8.0f) ? fSlow29 : ((fSlow139 >= 7.0f) ? fSlow28 : fSlow27))) : ((fSlow139 >= 3.0f) ? ((fSlow139 >= 5.0f) ? fSlow26 : ((fSlow139 >= 4.0f) ? fSlow25 : fSlow24)) : ((fSlow139 >= 2.0f) ? fSlow23 : ((fSlow139 >= 1.0f) ? fSlow22 : fSlow21)))) * std::pow(2.0f, 0.083333336f * (fSlow137 + (-69.0f - fSlow139)));
		float fSlow141 = fConst11 * std::max<float>(16.0f, std::min<float>(((iSlow95) ? static_cast<float>(fVslider27) : ((iSlow15) ? fSlow140 : fSlow138)), 1.6e+04f));
		float fSlow142 = std::sin(fSlow141);
		float fSlow143 = std::cos(fSlow141);
		float fSlow144 = static_cast<float>(fButton18);
		int iSlow145 = fSlow144 == 0.0f;
		float fTemp118 = fTempPerm22;
		float fSlow146 = fConst11 * std::max<float>(16.0f, std::min<float>(((iSlow95) ? static_cast<float>(fVslider28) : ((iSlow15) ? 2.0f * fSlow140 : 2.0f * fSlow138)), 1.6e+04f));
		float fSlow147 = std::cos(fSlow146);
		float fSlow148 = std::sin(fSlow146);
		float fSlow149 = static_cast<float>(fButton19);
		int iSlow150 = fSlow149 == 0.0f;
		float fTemp124 = fTempPerm23;
		float fSlow151 = fConst11 * std::max<float>(16.0f, std::min<float>(((iSlow95) ? static_cast<float>(fVslider29) : ((iSlow15) ? 3.0f * fSlow140 : 3.0f * fSlow138)), 1.6e+04f));
		float fSlow152 = std::cos(fSlow151);
		float fSlow153 = std::sin(fSlow151);
		float fSlow154 = static_cast<float>(fButton20);
		int iSlow155 = fSlow154 == 0.0f;
		float fSlow156 = fConst1 * static_cast<float>(fHslider31);
		for (int i0 = 0; i0 < count; i0 = faust_wrap_add(i0, 1)) {
			fRec0[0] = fSlow2 + fConst2 * fRec0[1];
			iRec7[0] = faust_wrap_add(1, iRec7[1]);
			int iTemp0 = (iRec7[1] % 32) == 0;
			int iTemp1 = static_cast<float>(iTemp0) != 0.0f;
			if (iTemp1) {
				fTemp2 = std::max<float>(1.0f, fSlow3 * fRec6[1]);
			}
			fRec1[0] = ((iTemp0) ? fTemp2 : fRec1[1]);
			float fTemp3 = ((iTemp0) ? ((iSlow4) ? 1.0f / fRec1[0] : 1.0f) : fRec2[1]);
			fRec2[0] = fTemp3;
			float fTemp4 = static_cast<float>(input0[i0]);
			fVec0[0] = fTemp4;
			fRec10[0] = fTemp4 - fVec0[1] + 0.995f * fRec10[1];
			float fTemp5 = static_cast<float>(input1[i0]);
			fVec1[0] = fTemp5;
			fRec11[0] = fTemp5 - fVec1[1] + 0.995f * fRec11[1];
			float fTemp6 = fSlow8 * (fRec10[0] + fRec11[0]);
			float fTemp7 = fSlow7 * fRec10[0] + fTemp6;
			float fTemp8 = std::fabs(fTemp7);
			fRec9[0] = std::max<float>(fTemp8, fConst6 * fRec9[1] + fConst7 * fTemp8);
			fHbargraph0 = static_cast<FAUSTFLOAT>(static_cast<float>(fRec9[0] > fSlow9));
			fVec2[0] = fSlow10;
			iRec12[0] = (fSlow10 > fVec2[1]) + faust_wrap_mul(faust_wrap_add(iRec12[1], iRec12[1] > 0), fSlow10 <= fVec2[1]);
			float fTemp9 = static_cast<float>(iRec12[0]);
			fRec13[0] = fSlow12 + fConst2 * fRec13[1];
			float fTemp10 = fTemp7 * (1.0f - std::max<float>(0.0f, std::min<float>(fConst9 * fTemp9, 1.0f + fSlow11 * (fConst8 - fTemp9)))) * fRec13[0];
			float fTemp11 = fSlow5 * fTemp10;
			fVec3[0] = fTemp11;
			fRec8[0] = -(fConst4 * (fConst5 * fRec8[1] - (fTemp11 + fVec3[1])));
			if (iTemp1) {
				fTemp12 = std::pow(0.001f, fConst10 / fRec0[0]);
			}
			fRec14[0] = ((iTemp0) ? fTemp12 : fRec14[1]);
			if (iTemp1) {
				fTemp13 = std::min<float>(fRec14[0], fSlow13);
			}
			fRec15[0] = ((iTemp0) ? fTemp13 : fRec15[1]);
			float fTemp14 = ((iTemp0) ? ((iSlow4 & (fRec1[0] > 1.0f)) ? fRec15[0] : fRec14[0]) : fRec5[1]);
			fRec16[0] = ((iTemp0) ? fSlow35 : fRec16[1]);
			fRec17[0] = ((iTemp0) ? fSlow36 : fRec17[1]);
			float fTemp15 = fTemp3 * fRec8[0] + fTemp14 * (fRec16[0] * fRec3[1] - fRec17[0] * fRec4[1]);
			fRec3[0] = fTemp15;
			float fTemp16 = fRec3[1] * fRec17[0] + fRec16[0] * fRec4[1];
			fRec4[0] = fTemp14 * fTemp16;
			fRec5[0] = fTemp14;
			float fTemp17 = StockDsp_faustpower2_f(fTemp14) * StockDsp_faustpower2_f(fTemp16) + StockDsp_faustpower2_f(fTemp15);
			fRec6[0] = ((iTemp0) ? fTemp17 : std::max<float>(fTemp17, fRec6[1]));
			if (iTemp1) {
				fTemp18 = 2.0f / fTemp12;
			}
			fRec18[0] = ((iTemp0) ? fTemp18 : fRec18[1]);
			fVec4[0] = fSlow37;
			fRec19[0] = fSlow37 + fRec19[1] * static_cast<float>(fVec4[1] >= fSlow37);
			iRec20[0] = faust_wrap_mul(iSlow38, faust_wrap_add(1, iRec20[1]));
			if (iTemp1) {
				fTemp19 = std::max<float>(1.0f, fSlow3 * fRec22[1]);
			}
			fRec21[0] = ((iTemp0) ? fTemp19 : fRec21[1]);
			float fTemp20 = ((iTemp0) ? ((iSlow4 & (fRec21[0] > 1.0f)) ? fRec15[0] : fRec14[0]) : fRec25[1]);
			fRec27[0] = ((iTemp0) ? fSlow40 : fRec27[1]);
			fRec28[0] = ((iTemp0) ? fSlow41 : fRec28[1]);
			float fTemp21 = fRec27[0] * fRec23[1] + fRec28[0] * fRec26[1];
			float fTemp22 = ((iTemp0) ? ((iSlow4) ? 1.0f / fRec21[0] : 1.0f) : fRec24[1]);
			float fTemp23 = fRec8[0] * fTemp22 + fTemp20 * (fRec23[1] * fRec28[0] - fRec27[0] * fRec26[1]);
			float fTemp24 = StockDsp_faustpower2_f(fTemp20) * StockDsp_faustpower2_f(fTemp21) + StockDsp_faustpower2_f(fTemp23);
			fRec22[0] = ((iTemp0) ? fTemp24 : std::max<float>(fTemp24, fRec22[1]));
			fRec23[0] = fTemp23;
			fRec24[0] = fTemp22;
			fRec25[0] = fTemp20;
			fRec26[0] = fTemp20 * fTemp21;
			fVec5[0] = fSlow42;
			fRec29[0] = fSlow42 + fRec29[1] * static_cast<float>(fVec5[1] >= fSlow42);
			iRec30[0] = faust_wrap_mul(iSlow43, faust_wrap_add(1, iRec30[1]));
			if (iTemp1) {
				fTemp25 = std::max<float>(1.0f, fSlow3 * fRec32[1]);
			}
			fRec31[0] = ((iTemp0) ? fTemp25 : fRec31[1]);
			float fTemp26 = ((iTemp0) ? ((iSlow4 & (fRec31[0] > 1.0f)) ? fRec15[0] : fRec14[0]) : fRec35[1]);
			fRec37[0] = ((iTemp0) ? fSlow45 : fRec37[1]);
			fRec38[0] = ((iTemp0) ? fSlow46 : fRec38[1]);
			float fTemp27 = fRec37[0] * fRec33[1] + fRec38[0] * fRec34[1];
			float fTemp28 = ((iTemp0) ? ((iSlow4) ? 1.0f / fRec31[0] : 1.0f) : fRec36[1]);
			float fTemp29 = fRec8[0] * fTemp28 + fTemp26 * (fRec33[1] * fRec38[0] - fRec37[0] * fRec34[1]);
			float fTemp30 = StockDsp_faustpower2_f(fTemp26) * StockDsp_faustpower2_f(fTemp27) + StockDsp_faustpower2_f(fTemp29);
			fRec32[0] = ((iTemp0) ? fTemp30 : std::max<float>(fTemp30, fRec32[1]));
			fRec33[0] = fTemp29;
			fRec34[0] = fTemp26 * fTemp27;
			fRec35[0] = fTemp26;
			fRec36[0] = fTemp28;
			fVec6[0] = fSlow47;
			fRec39[0] = fSlow47 + fRec39[1] * static_cast<float>(fVec6[1] >= fSlow47);
			iRec40[0] = faust_wrap_mul(iSlow48, faust_wrap_add(1, iRec40[1]));
			if (iTemp1) {
				fTemp31 = std::max<float>(1.0f, fSlow3 * fRec44[1]);
			}
			fRec41[0] = ((iTemp0) ? fTemp31 : fRec41[1]);
			float fTemp32 = ((iTemp0) ? ((iSlow4) ? 1.0f / fRec41[0] : 1.0f) : fRec46[1]);
			float fTemp33 = ((iTemp0) ? ((iSlow4 & (fRec41[0] > 1.0f)) ? fRec15[0] : fRec14[0]) : fRec43[1]);
			fRec47[0] = ((iTemp0) ? fSlow55 : fRec47[1]);
			fRec48[0] = ((iTemp0) ? fSlow56 : fRec48[1]);
			float fTemp34 = fRec8[0] * fTemp32 + fTemp33 * (fRec47[0] * fRec42[1] - fRec48[0] * fRec45[1]);
			fRec42[0] = fTemp34;
			fRec43[0] = fTemp33;
			float fTemp35 = fRec42[1] * fRec48[0] + fRec47[0] * fRec45[1];
			float fTemp36 = StockDsp_faustpower2_f(fTemp33) * StockDsp_faustpower2_f(fTemp35) + StockDsp_faustpower2_f(fTemp34);
			fRec44[0] = ((iTemp0) ? fTemp36 : std::max<float>(fTemp36, fRec44[1]));
			fRec45[0] = fTemp33 * fTemp35;
			fRec46[0] = fTemp32;
			fVec7[0] = fSlow57;
			fRec49[0] = fSlow57 + fRec49[1] * static_cast<float>(fVec7[1] >= fSlow57);
			iRec50[0] = faust_wrap_mul(iSlow58, faust_wrap_add(1, iRec50[1]));
			if (iTemp1) {
				fTemp37 = std::max<float>(1.0f, fSlow3 * fRec56[1]);
			}
			fRec51[0] = ((iTemp0) ? fTemp37 : fRec51[1]);
			float fTemp38 = ((iTemp0) ? ((iSlow4) ? 1.0f / fRec51[0] : 1.0f) : fRec52[1]);
			fRec52[0] = fTemp38;
			float fTemp39 = ((iTemp0) ? ((iSlow4 & (fRec51[0] > 1.0f)) ? fRec15[0] : fRec14[0]) : fRec55[1]);
			fRec57[0] = ((iTemp0) ? fSlow60 : fRec57[1]);
			fRec58[0] = ((iTemp0) ? fSlow61 : fRec58[1]);
			float fTemp40 = fRec57[0] * fRec54[1] + fRec58[0] * fRec53[1];
			fRec53[0] = fTemp39 * fTemp40;
			float fTemp41 = fRec8[0] * fTemp38 + fTemp39 * (fRec54[1] * fRec58[0] - fRec57[0] * fRec53[1]);
			fRec54[0] = fTemp41;
			fRec55[0] = fTemp39;
			float fTemp42 = StockDsp_faustpower2_f(fTemp39) * StockDsp_faustpower2_f(fTemp40) + StockDsp_faustpower2_f(fTemp41);
			fRec56[0] = ((iTemp0) ? fTemp42 : std::max<float>(fTemp42, fRec56[1]));
			fVec8[0] = fSlow62;
			fRec59[0] = fSlow62 + fRec59[1] * static_cast<float>(fVec8[1] >= fSlow62);
			iRec60[0] = faust_wrap_mul(iSlow63, faust_wrap_add(1, iRec60[1]));
			if (iTemp1) {
				fTemp43 = std::max<float>(1.0f, fSlow3 * fRec64[1]);
			}
			fRec61[0] = ((iTemp0) ? fTemp43 : fRec61[1]);
			float fTemp44 = ((iTemp0) ? ((iSlow4) ? 1.0f / fRec61[0] : 1.0f) : fRec63[1]);
			float fTemp45 = ((iTemp0) ? ((iSlow4 & (fRec61[0] > 1.0f)) ? fRec15[0] : fRec14[0]) : fRec66[1]);
			fRec67[0] = ((iTemp0) ? fSlow65 : fRec67[1]);
			fRec68[0] = ((iTemp0) ? fSlow66 : fRec68[1]);
			float fTemp46 = fRec8[0] * fTemp44 + fTemp45 * (fRec67[0] * fRec62[1] - fRec68[0] * fRec65[1]);
			fRec62[0] = fTemp46;
			fRec63[0] = fTemp44;
			float fTemp47 = fRec62[1] * fRec68[0] + fRec67[0] * fRec65[1];
			float fTemp48 = StockDsp_faustpower2_f(fTemp45) * StockDsp_faustpower2_f(fTemp47) + StockDsp_faustpower2_f(fTemp46);
			fRec64[0] = ((iTemp0) ? fTemp48 : std::max<float>(fTemp48, fRec64[1]));
			fRec65[0] = fTemp45 * fTemp47;
			fRec66[0] = fTemp45;
			fVec9[0] = fSlow67;
			fRec69[0] = fSlow67 + fRec69[1] * static_cast<float>(fVec9[1] >= fSlow67);
			iRec70[0] = faust_wrap_mul(iSlow68, faust_wrap_add(1, iRec70[1]));
			if (iTemp1) {
				fTemp49 = std::max<float>(1.0f, fSlow3 * fRec73[1]);
			}
			fRec71[0] = ((iTemp0) ? fTemp49 : fRec71[1]);
			float fTemp50 = ((iTemp0) ? ((iSlow4 & (fRec71[0] > 1.0f)) ? fRec15[0] : fRec14[0]) : fRec76[1]);
			fRec77[0] = ((iTemp0) ? fSlow75 : fRec77[1]);
			fRec78[0] = ((iTemp0) ? fSlow76 : fRec78[1]);
			float fTemp51 = fRec77[0] * fRec74[1] + fRec78[0] * fRec72[1];
			fRec72[0] = fTemp50 * fTemp51;
			float fTemp52 = ((iTemp0) ? ((iSlow4) ? 1.0f / fRec71[0] : 1.0f) : fRec75[1]);
			float fTemp53 = fRec8[0] * fTemp52 + fTemp50 * (fRec74[1] * fRec78[0] - fRec77[0] * fRec72[1]);
			float fTemp54 = StockDsp_faustpower2_f(fTemp50) * StockDsp_faustpower2_f(fTemp51) + StockDsp_faustpower2_f(fTemp53);
			fRec73[0] = ((iTemp0) ? fTemp54 : std::max<float>(fTemp54, fRec73[1]));
			fRec74[0] = fTemp53;
			fRec75[0] = fTemp52;
			fRec76[0] = fTemp50;
			fVec10[0] = fSlow77;
			fRec79[0] = fSlow77 + fRec79[1] * static_cast<float>(fVec10[1] >= fSlow77);
			iRec80[0] = faust_wrap_mul(iSlow78, faust_wrap_add(1, iRec80[1]));
			if (iTemp1) {
				fTemp55 = std::max<float>(1.0f, fSlow3 * fRec85[1]);
			}
			fRec81[0] = ((iTemp0) ? fTemp55 : fRec81[1]);
			float fTemp56 = ((iTemp0) ? ((iSlow4 & (fRec81[0] > 1.0f)) ? fRec15[0] : fRec14[0]) : fRec82[1]);
			fRec82[0] = fTemp56;
			fRec87[0] = ((iTemp0) ? fSlow80 : fRec87[1]);
			fRec88[0] = ((iTemp0) ? fSlow81 : fRec88[1]);
			float fTemp57 = fRec87[0] * fRec86[1] + fRec88[0] * fRec83[1];
			fRec83[0] = fTemp56 * fTemp57;
			float fTemp58 = ((iTemp0) ? ((iSlow4) ? 1.0f / fRec81[0] : 1.0f) : fRec84[1]);
			fRec84[0] = fTemp58;
			float fTemp59 = fRec8[0] * fTemp58 + fTemp56 * (fRec86[1] * fRec88[0] - fRec87[0] * fRec83[1]);
			float fTemp60 = StockDsp_faustpower2_f(fTemp56) * StockDsp_faustpower2_f(fTemp57) + StockDsp_faustpower2_f(fTemp59);
			fRec85[0] = ((iTemp0) ? fTemp60 : std::max<float>(fTemp60, fRec85[1]));
			fRec86[0] = fTemp59;
			fVec11[0] = fSlow82;
			fRec89[0] = fSlow82 + fRec89[1] * static_cast<float>(fVec11[1] >= fSlow82);
			iRec90[0] = faust_wrap_mul(iSlow83, faust_wrap_add(1, iRec90[1]));
			if (iTemp1) {
				fTemp61 = std::max<float>(1.0f, fSlow3 * fRec96[1]);
			}
			fRec91[0] = ((iTemp0) ? fTemp61 : fRec91[1]);
			float fTemp62 = ((iTemp0) ? ((iSlow4 & (fRec91[0] > 1.0f)) ? fRec15[0] : fRec14[0]) : fRec92[1]);
			fRec92[0] = fTemp62;
			fRec97[0] = ((iTemp0) ? fSlow85 : fRec97[1]);
			fRec98[0] = ((iTemp0) ? fSlow86 : fRec98[1]);
			float fTemp63 = fRec97[0] * fRec95[1] + fRec98[0] * fRec93[1];
			fRec93[0] = fTemp62 * fTemp63;
			float fTemp64 = ((iTemp0) ? ((iSlow4) ? 1.0f / fRec91[0] : 1.0f) : fRec94[1]);
			fRec94[0] = fTemp64;
			float fTemp65 = fRec8[0] * fTemp64 + fTemp62 * (fRec95[1] * fRec98[0] - fRec97[0] * fRec93[1]);
			fRec95[0] = fTemp65;
			float fTemp66 = StockDsp_faustpower2_f(fTemp62) * StockDsp_faustpower2_f(fTemp63) + StockDsp_faustpower2_f(fTemp65);
			fRec96[0] = ((iTemp0) ? fTemp66 : std::max<float>(fTemp66, fRec96[1]));
			fVec12[0] = fSlow87;
			fRec99[0] = fSlow87 + fRec99[1] * static_cast<float>(fVec12[1] >= fSlow87);
			iRec100[0] = faust_wrap_mul(iSlow88, faust_wrap_add(1, iRec100[1]));
			float fTemp67 = std::max<float>(-1.0f, std::min<float>(1.0f, fSlow1 * (fRec4[0] * fRec18[0] * StockDsp_faustpower2_f(1.0f - std::max<float>(0.0f, std::min<float>(fConst12 * fRec19[0], 1.0f) - fConst12 * static_cast<float>(iRec20[0]))) + fRec18[0] * fRec26[0] * StockDsp_faustpower2_f(1.0f - std::max<float>(0.0f, std::min<float>(fConst12 * fRec29[0], 1.0f) - fConst12 * static_cast<float>(iRec30[0]))) + fRec18[0] * fRec34[0] * StockDsp_faustpower2_f(1.0f - std::max<float>(0.0f, std::min<float>(fConst12 * fRec39[0], 1.0f) - fConst12 * static_cast<float>(iRec40[0]))) + fRec18[0] * fRec45[0] * StockDsp_faustpower2_f(1.0f - std::max<float>(0.0f, std::min<float>(fConst12 * fRec49[0], 1.0f) - fConst12 * static_cast<float>(iRec50[0]))) + fRec18[0] * fRec53[0] * StockDsp_faustpower2_f(1.0f - std::max<float>(0.0f, std::min<float>(fConst12 * fRec59[0], 1.0f) - fConst12 * static_cast<float>(iRec60[0]))) + fRec18[0] * fRec65[0] * StockDsp_faustpower2_f(1.0f - std::max<float>(0.0f, std::min<float>(fConst12 * fRec69[0], 1.0f) - fConst12 * static_cast<float>(iRec70[0]))) + fRec18[0] * fRec72[0] * StockDsp_faustpower2_f(1.0f - std::max<float>(0.0f, std::min<float>(fConst12 * fRec79[0], 1.0f) - fConst12 * static_cast<float>(iRec80[0]))) + fRec18[0] * fRec83[0] * StockDsp_faustpower2_f(1.0f - std::max<float>(0.0f, std::min<float>(fConst12 * fRec89[0], 1.0f) - fConst12 * static_cast<float>(iRec90[0]))) + fRec18[0] * fRec93[0] * StockDsp_faustpower2_f(1.0f - std::max<float>(0.0f, std::min<float>(fConst12 * fRec99[0], 1.0f) - fConst12 * static_cast<float>(iRec100[0]))))));
			fRec101[0] = fSlow89 + fConst2 * fRec101[1];
			output0[i0] = static_cast<FAUSTFLOAT>(fSlow0 * fTemp67 * (1.0f - 0.33333334f * StockDsp_faustpower2_f(fTemp67)) * fRec101[0] + fTemp10 * (1.0f - fRec101[0]));
			fRec102[0] = fSlow90 + fConst2 * fRec102[1];
			if (iTemp1) {
				fTemp68 = std::max<float>(1.0f, fSlow3 * fRec105[1]);
			}
			fRec103[0] = ((iTemp0) ? fTemp68 : fRec103[1]);
			float fTemp69 = ((iTemp0) ? ((iSlow4) ? 1.0f / fRec103[0] : 1.0f) : fRec108[1]);
			float fTemp70 = fTemp6 + fSlow7 * fRec11[0];
			float fTemp71 = std::fabs(fTemp70);
			fRec110[0] = std::max<float>(fTemp71, fConst6 * fRec110[1] + fConst7 * fTemp71);
			fHbargraph1 = static_cast<FAUSTFLOAT>(static_cast<float>(fRec110[0] > fSlow91));
			fVec13[0] = fSlow92;
			iRec111[0] = (fSlow92 > fVec13[1]) + faust_wrap_mul(faust_wrap_add(iRec111[1], iRec111[1] > 0), fSlow92 <= fVec13[1]);
			float fTemp72 = static_cast<float>(iRec111[0]);
			fRec112[0] = fSlow94 + fConst2 * fRec112[1];
			float fTemp73 = fTemp70 * (1.0f - std::max<float>(0.0f, std::min<float>(fConst9 * fTemp72, 1.0f + fSlow93 * (fConst8 - fTemp72)))) * fRec112[0];
			float fTemp74 = fSlow5 * fTemp73;
			fVec14[0] = fTemp74;
			fRec109[0] = -(fConst4 * (fConst5 * fRec109[1] - (fTemp74 + fVec14[1])));
			if (iTemp1) {
				fTemp75 = std::pow(0.001f, fConst10 / fRec102[0]);
			}
			fRec113[0] = ((iTemp0) ? fTemp75 : fRec113[1]);
			if (iTemp1) {
				fTemp76 = std::min<float>(fRec113[0], fSlow13);
			}
			fRec114[0] = ((iTemp0) ? fTemp76 : fRec114[1]);
			float fTemp77 = ((iTemp0) ? ((iSlow4 & (fRec103[0] > 1.0f)) ? fRec114[0] : fRec113[0]) : fRec106[1]);
			fRec115[0] = ((iTemp0) ? fSlow102 : fRec115[1]);
			fRec116[0] = ((iTemp0) ? fSlow103 : fRec116[1]);
			float fTemp78 = fTemp69 * fRec109[0] + fTemp77 * (fRec115[0] * fRec104[1] - fRec116[0] * fRec107[1]);
			fRec104[0] = fTemp78;
			float fTemp79 = fRec104[1] * fRec116[0] + fRec115[0] * fRec107[1];
			float fTemp80 = StockDsp_faustpower2_f(fTemp77) * StockDsp_faustpower2_f(fTemp79) + StockDsp_faustpower2_f(fTemp78);
			fRec105[0] = ((iTemp0) ? fTemp80 : std::max<float>(fTemp80, fRec105[1]));
			fRec106[0] = fTemp77;
			fRec107[0] = fTemp77 * fTemp79;
			fRec108[0] = fTemp69;
			if (iTemp1) {
				fTemp81 = 2.0f / fTemp75;
			}
			fRec117[0] = ((iTemp0) ? fTemp81 : fRec117[1]);
			fVec15[0] = fSlow104;
			fRec118[0] = fSlow104 + fRec118[1] * static_cast<float>(fVec15[1] >= fSlow104);
			iRec119[0] = faust_wrap_mul(iSlow105, faust_wrap_add(1, iRec119[1]));
			if (iTemp1) {
				fTemp82 = std::max<float>(1.0f, fSlow3 * fRec125[1]);
			}
			fRec120[0] = ((iTemp0) ? fTemp82 : fRec120[1]);
			float fTemp83 = ((iTemp0) ? ((iSlow4) ? 1.0f / fRec120[0] : 1.0f) : fRec122[1]);
			float fTemp84 = ((iTemp0) ? ((iSlow4 & (fRec120[0] > 1.0f)) ? fRec114[0] : fRec113[0]) : fRec123[1]);
			fRec126[0] = ((iTemp0) ? fSlow107 : fRec126[1]);
			fRec127[0] = ((iTemp0) ? fSlow108 : fRec127[1]);
			float fTemp85 = fRec109[0] * fTemp83 + fTemp84 * (fRec126[0] * fRec121[1] - fRec127[0] * fRec124[1]);
			fRec121[0] = fTemp85;
			fRec122[0] = fTemp83;
			fRec123[0] = fTemp84;
			float fTemp86 = fRec121[1] * fRec127[0] + fRec126[0] * fRec124[1];
			fRec124[0] = fTemp84 * fTemp86;
			float fTemp87 = StockDsp_faustpower2_f(fTemp84) * StockDsp_faustpower2_f(fTemp86) + StockDsp_faustpower2_f(fTemp85);
			fRec125[0] = ((iTemp0) ? fTemp87 : std::max<float>(fTemp87, fRec125[1]));
			fVec16[0] = fSlow109;
			fRec128[0] = fSlow109 + fRec128[1] * static_cast<float>(fVec16[1] >= fSlow109);
			iRec129[0] = faust_wrap_mul(iSlow110, faust_wrap_add(1, iRec129[1]));
			if (iTemp1) {
				fTemp88 = std::max<float>(1.0f, fSlow3 * fRec132[1]);
			}
			fRec130[0] = ((iTemp0) ? fTemp88 : fRec130[1]);
			float fTemp89 = ((iTemp0) ? ((iSlow4) ? 1.0f / fRec130[0] : 1.0f) : fRec135[1]);
			float fTemp90 = ((iTemp0) ? ((iSlow4 & (fRec130[0] > 1.0f)) ? fRec114[0] : fRec113[0]) : fRec133[1]);
			fRec136[0] = ((iTemp0) ? fSlow112 : fRec136[1]);
			fRec137[0] = ((iTemp0) ? fSlow113 : fRec137[1]);
			float fTemp91 = fRec109[0] * fTemp89 + fTemp90 * (fRec136[0] * fRec131[1] - fRec137[0] * fRec134[1]);
			fRec131[0] = fTemp91;
			float fTemp92 = fRec131[1] * fRec137[0] + fRec136[0] * fRec134[1];
			float fTemp93 = StockDsp_faustpower2_f(fTemp90) * StockDsp_faustpower2_f(fTemp92) + StockDsp_faustpower2_f(fTemp91);
			fRec132[0] = ((iTemp0) ? fTemp93 : std::max<float>(fTemp93, fRec132[1]));
			fRec133[0] = fTemp90;
			fRec134[0] = fTemp90 * fTemp92;
			fRec135[0] = fTemp89;
			fVec17[0] = fSlow114;
			fRec138[0] = fSlow114 + fRec138[1] * static_cast<float>(fVec17[1] >= fSlow114);
			iRec139[0] = faust_wrap_mul(iSlow115, faust_wrap_add(1, iRec139[1]));
			if (iTemp1) {
				fTemp94 = std::max<float>(1.0f, fSlow3 * fRec143[1]);
			}
			fRec140[0] = ((iTemp0) ? fTemp94 : fRec140[1]);
			float fTemp95 = ((iTemp0) ? ((iSlow4) ? 1.0f / fRec140[0] : 1.0f) : fRec141[1]);
			fRec141[0] = fTemp95;
			float fTemp96 = ((iTemp0) ? ((iSlow4 & (fRec140[0] > 1.0f)) ? fRec114[0] : fRec113[0]) : fRec142[1]);
			fRec142[0] = fTemp96;
			fRec146[0] = ((iTemp0) ? fSlow122 : fRec146[1]);
			fRec147[0] = ((iTemp0) ? fSlow123 : fRec147[1]);
			float fTemp97 = fRec146[0] * fRec145[1] + fRec147[0] * fRec144[1];
			float fTemp98 = fRec109[0] * fTemp95 + fTemp96 * (fRec145[1] * fRec147[0] - fRec146[0] * fRec144[1]);
			float fTemp99 = StockDsp_faustpower2_f(fTemp96) * StockDsp_faustpower2_f(fTemp97) + StockDsp_faustpower2_f(fTemp98);
			fRec143[0] = ((iTemp0) ? fTemp99 : std::max<float>(fTemp99, fRec143[1]));
			fRec144[0] = fTemp96 * fTemp97;
			fRec145[0] = fTemp98;
			fVec18[0] = fSlow124;
			fRec148[0] = fSlow124 + fRec148[1] * static_cast<float>(fVec18[1] >= fSlow124);
			iRec149[0] = faust_wrap_mul(iSlow125, faust_wrap_add(1, iRec149[1]));
			if (iTemp1) {
				fTemp100 = std::max<float>(1.0f, fSlow3 * fRec153[1]);
			}
			fRec150[0] = ((iTemp0) ? fTemp100 : fRec150[1]);
			float fTemp101 = ((iTemp0) ? ((iSlow4) ? 1.0f / fRec150[0] : 1.0f) : fRec154[1]);
			float fTemp102 = ((iTemp0) ? ((iSlow4 & (fRec150[0] > 1.0f)) ? fRec114[0] : fRec113[0]) : fRec152[1]);
			fRec156[0] = ((iTemp0) ? fSlow127 : fRec156[1]);
			fRec157[0] = ((iTemp0) ? fSlow128 : fRec157[1]);
			float fTemp103 = fRec109[0] * fTemp101 + fTemp102 * (fRec156[0] * fRec151[1] - fRec157[0] * fRec155[1]);
			fRec151[0] = fTemp103;
			fRec152[0] = fTemp102;
			float fTemp104 = fRec151[1] * fRec157[0] + fRec156[0] * fRec155[1];
			float fTemp105 = StockDsp_faustpower2_f(fTemp102) * StockDsp_faustpower2_f(fTemp104) + StockDsp_faustpower2_f(fTemp103);
			fRec153[0] = ((iTemp0) ? fTemp105 : std::max<float>(fTemp105, fRec153[1]));
			fRec154[0] = fTemp101;
			fRec155[0] = fTemp102 * fTemp104;
			fVec19[0] = fSlow129;
			fRec158[0] = fSlow129 + fRec158[1] * static_cast<float>(fVec19[1] >= fSlow129);
			iRec159[0] = faust_wrap_mul(iSlow130, faust_wrap_add(1, iRec159[1]));
			if (iTemp1) {
				fTemp106 = std::max<float>(1.0f, fSlow3 * fRec164[1]);
			}
			fRec160[0] = ((iTemp0) ? fTemp106 : fRec160[1]);
			float fTemp107 = ((iTemp0) ? ((iSlow4 & (fRec160[0] > 1.0f)) ? fRec114[0] : fRec113[0]) : fRec161[1]);
			fRec161[0] = fTemp107;
			float fTemp108 = ((iTemp0) ? ((iSlow4) ? 1.0f / fRec160[0] : 1.0f) : fRec162[1]);
			fRec162[0] = fTemp108;
			fRec166[0] = ((iTemp0) ? fSlow132 : fRec166[1]);
			fRec167[0] = ((iTemp0) ? fSlow133 : fRec167[1]);
			float fTemp109 = fRec166[0] * fRec165[1] + fRec167[0] * fRec163[1];
			fRec163[0] = fTemp107 * fTemp109;
			float fTemp110 = fRec109[0] * fTemp108 + fTemp107 * (fRec165[1] * fRec167[0] - fRec166[0] * fRec163[1]);
			float fTemp111 = StockDsp_faustpower2_f(fTemp107) * StockDsp_faustpower2_f(fTemp109) + StockDsp_faustpower2_f(fTemp110);
			fRec164[0] = ((iTemp0) ? fTemp111 : std::max<float>(fTemp111, fRec164[1]));
			fRec165[0] = fTemp110;
			fVec20[0] = fSlow134;
			fRec168[0] = fSlow134 + fRec168[1] * static_cast<float>(fVec20[1] >= fSlow134);
			iRec169[0] = faust_wrap_mul(iSlow135, faust_wrap_add(1, iRec169[1]));
			if (iTemp1) {
				fTemp112 = std::max<float>(1.0f, fSlow3 * fRec173[1]);
			}
			fRec170[0] = ((iTemp0) ? fTemp112 : fRec170[1]);
			float fTemp113 = ((iTemp0) ? ((iSlow4) ? 1.0f / fRec170[0] : 1.0f) : fRec171[1]);
			fRec171[0] = fTemp113;
			float fTemp114 = ((iTemp0) ? ((iSlow4 & (fRec170[0] > 1.0f)) ? fRec114[0] : fRec113[0]) : fRec174[1]);
			fRec176[0] = ((iTemp0) ? fSlow142 : fRec176[1]);
			fRec177[0] = ((iTemp0) ? fSlow143 : fRec177[1]);
			float fTemp115 = fRec176[0] * fRec175[1] + fRec177[0] * fRec172[1];
			fRec172[0] = fTemp114 * fTemp115;
			float fTemp116 = fRec109[0] * fTemp113 + fTemp114 * (fRec175[1] * fRec177[0] - fRec176[0] * fRec172[1]);
			float fTemp117 = StockDsp_faustpower2_f(fTemp114) * StockDsp_faustpower2_f(fTemp115) + StockDsp_faustpower2_f(fTemp116);
			fRec173[0] = ((iTemp0) ? fTemp117 : std::max<float>(fTemp117, fRec173[1]));
			fRec174[0] = fTemp114;
			fRec175[0] = fTemp116;
			fVec21[0] = fSlow144;
			fRec178[0] = fSlow144 + fRec178[1] * static_cast<float>(fVec21[1] >= fSlow144);
			iRec179[0] = faust_wrap_mul(iSlow145, faust_wrap_add(1, iRec179[1]));
			if (iTemp1) {
				fTemp118 = std::max<float>(1.0f, fSlow3 * fRec184[1]);
			}
			fRec180[0] = ((iTemp0) ? fTemp118 : fRec180[1]);
			float fTemp119 = ((iTemp0) ? ((iSlow4) ? 1.0f / fRec180[0] : 1.0f) : fRec185[1]);
			float fTemp120 = ((iTemp0) ? ((iSlow4 & (fRec180[0] > 1.0f)) ? fRec114[0] : fRec113[0]) : fRec183[1]);
			fRec186[0] = ((iTemp0) ? fSlow147 : fRec186[1]);
			fRec187[0] = ((iTemp0) ? fSlow148 : fRec187[1]);
			float fTemp121 = fRec109[0] * fTemp119 + fTemp120 * (fRec186[0] * fRec181[1] - fRec187[0] * fRec182[1]);
			fRec181[0] = fTemp121;
			float fTemp122 = fRec181[1] * fRec187[0] + fRec186[0] * fRec182[1];
			fRec182[0] = fTemp120 * fTemp122;
			fRec183[0] = fTemp120;
			float fTemp123 = StockDsp_faustpower2_f(fTemp120) * StockDsp_faustpower2_f(fTemp122) + StockDsp_faustpower2_f(fTemp121);
			fRec184[0] = ((iTemp0) ? fTemp123 : std::max<float>(fTemp123, fRec184[1]));
			fRec185[0] = fTemp119;
			fVec22[0] = fSlow149;
			fRec188[0] = fSlow149 + fRec188[1] * static_cast<float>(fVec22[1] >= fSlow149);
			iRec189[0] = faust_wrap_mul(iSlow150, faust_wrap_add(1, iRec189[1]));
			if (iTemp1) {
				fTemp124 = std::max<float>(1.0f, fSlow3 * fRec194[1]);
			}
			fRec190[0] = ((iTemp0) ? fTemp124 : fRec190[1]);
			float fTemp125 = ((iTemp0) ? ((iSlow4) ? 1.0f / fRec190[0] : 1.0f) : fRec191[1]);
			fRec191[0] = fTemp125;
			float fTemp126 = ((iTemp0) ? ((iSlow4 & (fRec190[0] > 1.0f)) ? fRec114[0] : fRec113[0]) : fRec195[1]);
			fRec196[0] = ((iTemp0) ? fSlow152 : fRec196[1]);
			fRec197[0] = ((iTemp0) ? fSlow153 : fRec197[1]);
			float fTemp127 = fRec109[0] * fTemp125 + fTemp126 * (fRec196[0] * fRec192[1] - fRec197[0] * fRec193[1]);
			fRec192[0] = fTemp127;
			float fTemp128 = fRec192[1] * fRec197[0] + fRec196[0] * fRec193[1];
			fRec193[0] = fTemp126 * fTemp128;
			float fTemp129 = StockDsp_faustpower2_f(fTemp126) * StockDsp_faustpower2_f(fTemp128) + StockDsp_faustpower2_f(fTemp127);
			fRec194[0] = ((iTemp0) ? fTemp129 : std::max<float>(fTemp129, fRec194[1]));
			fRec195[0] = fTemp126;
			fVec23[0] = fSlow154;
			fRec198[0] = fSlow154 + fRec198[1] * static_cast<float>(fVec23[1] >= fSlow154);
			iRec199[0] = faust_wrap_mul(iSlow155, faust_wrap_add(1, iRec199[1]));
			float fTemp130 = std::max<float>(-1.0f, std::min<float>(1.0f, fSlow1 * (fRec107[0] * fRec117[0] * StockDsp_faustpower2_f(1.0f - std::max<float>(0.0f, std::min<float>(fConst12 * fRec118[0], 1.0f) - fConst12 * static_cast<float>(iRec119[0]))) + fRec117[0] * fRec124[0] * StockDsp_faustpower2_f(1.0f - std::max<float>(0.0f, std::min<float>(fConst12 * fRec128[0], 1.0f) - fConst12 * static_cast<float>(iRec129[0]))) + fRec117[0] * fRec134[0] * StockDsp_faustpower2_f(1.0f - std::max<float>(0.0f, std::min<float>(fConst12 * fRec138[0], 1.0f) - fConst12 * static_cast<float>(iRec139[0]))) + fRec117[0] * fRec144[0] * StockDsp_faustpower2_f(1.0f - std::max<float>(0.0f, std::min<float>(fConst12 * fRec148[0], 1.0f) - fConst12 * static_cast<float>(iRec149[0]))) + fRec117[0] * fRec155[0] * StockDsp_faustpower2_f(1.0f - std::max<float>(0.0f, std::min<float>(fConst12 * fRec158[0], 1.0f) - fConst12 * static_cast<float>(iRec159[0]))) + fRec117[0] * fRec163[0] * StockDsp_faustpower2_f(1.0f - std::max<float>(0.0f, std::min<float>(fConst12 * fRec168[0], 1.0f) - fConst12 * static_cast<float>(iRec169[0]))) + fRec117[0] * fRec172[0] * StockDsp_faustpower2_f(1.0f - std::max<float>(0.0f, std::min<float>(fConst12 * fRec178[0], 1.0f) - fConst12 * static_cast<float>(iRec179[0]))) + fRec117[0] * fRec182[0] * StockDsp_faustpower2_f(1.0f - std::max<float>(0.0f, std::min<float>(fConst12 * fRec188[0], 1.0f) - fConst12 * static_cast<float>(iRec189[0]))) + fRec117[0] * fRec193[0] * StockDsp_faustpower2_f(1.0f - std::max<float>(0.0f, std::min<float>(fConst12 * fRec198[0], 1.0f) - fConst12 * static_cast<float>(iRec199[0]))))));
			fRec200[0] = fSlow156 + fConst2 * fRec200[1];
			output1[i0] = static_cast<FAUSTFLOAT>(fSlow0 * fTemp130 * (1.0f - 0.33333334f * StockDsp_faustpower2_f(fTemp130)) * fRec200[0] + fTemp73 * (1.0f - fRec200[0]));
			fRec0[1] = fRec0[0];
			iRec7[1] = iRec7[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fVec0[1] = fVec0[0];
			fRec10[1] = fRec10[0];
			fVec1[1] = fVec1[0];
			fRec11[1] = fRec11[0];
			fRec9[1] = fRec9[0];
			fVec2[1] = fVec2[0];
			iRec12[1] = iRec12[0];
			fRec13[1] = fRec13[0];
			fVec3[1] = fVec3[0];
			fRec8[1] = fRec8[0];
			fRec14[1] = fRec14[0];
			fRec15[1] = fRec15[0];
			fRec16[1] = fRec16[0];
			fRec17[1] = fRec17[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fRec18[1] = fRec18[0];
			fVec4[1] = fVec4[0];
			fRec19[1] = fRec19[0];
			iRec20[1] = iRec20[0];
			fRec21[1] = fRec21[0];
			fRec27[1] = fRec27[0];
			fRec28[1] = fRec28[0];
			fRec22[1] = fRec22[0];
			fRec23[1] = fRec23[0];
			fRec24[1] = fRec24[0];
			fRec25[1] = fRec25[0];
			fRec26[1] = fRec26[0];
			fVec5[1] = fVec5[0];
			fRec29[1] = fRec29[0];
			iRec30[1] = iRec30[0];
			fRec31[1] = fRec31[0];
			fRec37[1] = fRec37[0];
			fRec38[1] = fRec38[0];
			fRec32[1] = fRec32[0];
			fRec33[1] = fRec33[0];
			fRec34[1] = fRec34[0];
			fRec35[1] = fRec35[0];
			fRec36[1] = fRec36[0];
			fVec6[1] = fVec6[0];
			fRec39[1] = fRec39[0];
			iRec40[1] = iRec40[0];
			fRec41[1] = fRec41[0];
			fRec47[1] = fRec47[0];
			fRec48[1] = fRec48[0];
			fRec42[1] = fRec42[0];
			fRec43[1] = fRec43[0];
			fRec44[1] = fRec44[0];
			fRec45[1] = fRec45[0];
			fRec46[1] = fRec46[0];
			fVec7[1] = fVec7[0];
			fRec49[1] = fRec49[0];
			iRec50[1] = iRec50[0];
			fRec51[1] = fRec51[0];
			fRec52[1] = fRec52[0];
			fRec57[1] = fRec57[0];
			fRec58[1] = fRec58[0];
			fRec53[1] = fRec53[0];
			fRec54[1] = fRec54[0];
			fRec55[1] = fRec55[0];
			fRec56[1] = fRec56[0];
			fVec8[1] = fVec8[0];
			fRec59[1] = fRec59[0];
			iRec60[1] = iRec60[0];
			fRec61[1] = fRec61[0];
			fRec67[1] = fRec67[0];
			fRec68[1] = fRec68[0];
			fRec62[1] = fRec62[0];
			fRec63[1] = fRec63[0];
			fRec64[1] = fRec64[0];
			fRec65[1] = fRec65[0];
			fRec66[1] = fRec66[0];
			fVec9[1] = fVec9[0];
			fRec69[1] = fRec69[0];
			iRec70[1] = iRec70[0];
			fRec71[1] = fRec71[0];
			fRec77[1] = fRec77[0];
			fRec78[1] = fRec78[0];
			fRec72[1] = fRec72[0];
			fRec73[1] = fRec73[0];
			fRec74[1] = fRec74[0];
			fRec75[1] = fRec75[0];
			fRec76[1] = fRec76[0];
			fVec10[1] = fVec10[0];
			fRec79[1] = fRec79[0];
			iRec80[1] = iRec80[0];
			fRec81[1] = fRec81[0];
			fRec82[1] = fRec82[0];
			fRec87[1] = fRec87[0];
			fRec88[1] = fRec88[0];
			fRec83[1] = fRec83[0];
			fRec84[1] = fRec84[0];
			fRec85[1] = fRec85[0];
			fRec86[1] = fRec86[0];
			fVec11[1] = fVec11[0];
			fRec89[1] = fRec89[0];
			iRec90[1] = iRec90[0];
			fRec91[1] = fRec91[0];
			fRec92[1] = fRec92[0];
			fRec97[1] = fRec97[0];
			fRec98[1] = fRec98[0];
			fRec93[1] = fRec93[0];
			fRec94[1] = fRec94[0];
			fRec95[1] = fRec95[0];
			fRec96[1] = fRec96[0];
			fVec12[1] = fVec12[0];
			fRec99[1] = fRec99[0];
			iRec100[1] = iRec100[0];
			fRec101[1] = fRec101[0];
			fRec102[1] = fRec102[0];
			fRec103[1] = fRec103[0];
			fRec110[1] = fRec110[0];
			fVec13[1] = fVec13[0];
			iRec111[1] = iRec111[0];
			fRec112[1] = fRec112[0];
			fVec14[1] = fVec14[0];
			fRec109[1] = fRec109[0];
			fRec113[1] = fRec113[0];
			fRec114[1] = fRec114[0];
			fRec115[1] = fRec115[0];
			fRec116[1] = fRec116[0];
			fRec104[1] = fRec104[0];
			fRec105[1] = fRec105[0];
			fRec106[1] = fRec106[0];
			fRec107[1] = fRec107[0];
			fRec108[1] = fRec108[0];
			fRec117[1] = fRec117[0];
			fVec15[1] = fVec15[0];
			fRec118[1] = fRec118[0];
			iRec119[1] = iRec119[0];
			fRec120[1] = fRec120[0];
			fRec126[1] = fRec126[0];
			fRec127[1] = fRec127[0];
			fRec121[1] = fRec121[0];
			fRec122[1] = fRec122[0];
			fRec123[1] = fRec123[0];
			fRec124[1] = fRec124[0];
			fRec125[1] = fRec125[0];
			fVec16[1] = fVec16[0];
			fRec128[1] = fRec128[0];
			iRec129[1] = iRec129[0];
			fRec130[1] = fRec130[0];
			fRec136[1] = fRec136[0];
			fRec137[1] = fRec137[0];
			fRec131[1] = fRec131[0];
			fRec132[1] = fRec132[0];
			fRec133[1] = fRec133[0];
			fRec134[1] = fRec134[0];
			fRec135[1] = fRec135[0];
			fVec17[1] = fVec17[0];
			fRec138[1] = fRec138[0];
			iRec139[1] = iRec139[0];
			fRec140[1] = fRec140[0];
			fRec141[1] = fRec141[0];
			fRec142[1] = fRec142[0];
			fRec146[1] = fRec146[0];
			fRec147[1] = fRec147[0];
			fRec143[1] = fRec143[0];
			fRec144[1] = fRec144[0];
			fRec145[1] = fRec145[0];
			fVec18[1] = fVec18[0];
			fRec148[1] = fRec148[0];
			iRec149[1] = iRec149[0];
			fRec150[1] = fRec150[0];
			fRec156[1] = fRec156[0];
			fRec157[1] = fRec157[0];
			fRec151[1] = fRec151[0];
			fRec152[1] = fRec152[0];
			fRec153[1] = fRec153[0];
			fRec154[1] = fRec154[0];
			fRec155[1] = fRec155[0];
			fVec19[1] = fVec19[0];
			fRec158[1] = fRec158[0];
			iRec159[1] = iRec159[0];
			fRec160[1] = fRec160[0];
			fRec161[1] = fRec161[0];
			fRec162[1] = fRec162[0];
			fRec166[1] = fRec166[0];
			fRec167[1] = fRec167[0];
			fRec163[1] = fRec163[0];
			fRec164[1] = fRec164[0];
			fRec165[1] = fRec165[0];
			fVec20[1] = fVec20[0];
			fRec168[1] = fRec168[0];
			iRec169[1] = iRec169[0];
			fRec170[1] = fRec170[0];
			fRec171[1] = fRec171[0];
			fRec176[1] = fRec176[0];
			fRec177[1] = fRec177[0];
			fRec172[1] = fRec172[0];
			fRec173[1] = fRec173[0];
			fRec174[1] = fRec174[0];
			fRec175[1] = fRec175[0];
			fVec21[1] = fVec21[0];
			fRec178[1] = fRec178[0];
			iRec179[1] = iRec179[0];
			fRec180[1] = fRec180[0];
			fRec186[1] = fRec186[0];
			fRec187[1] = fRec187[0];
			fRec181[1] = fRec181[0];
			fRec182[1] = fRec182[0];
			fRec183[1] = fRec183[0];
			fRec184[1] = fRec184[0];
			fRec185[1] = fRec185[0];
			fVec22[1] = fVec22[0];
			fRec188[1] = fRec188[0];
			iRec189[1] = iRec189[0];
			fRec190[1] = fRec190[0];
			fRec191[1] = fRec191[0];
			fRec196[1] = fRec196[0];
			fRec197[1] = fRec197[0];
			fRec192[1] = fRec192[0];
			fRec193[1] = fRec193[0];
			fRec194[1] = fRec194[0];
			fRec195[1] = fRec195[0];
			fVec23[1] = fVec23[0];
			fRec198[1] = fRec198[0];
			iRec199[1] = iRec199[0];
			fRec200[1] = fRec200[0];
		}
		fTempPerm0 = fTemp2;
		fTempPerm1 = fTemp12;
		fTempPerm2 = fTemp13;
		fTempPerm3 = fTemp18;
		fTempPerm4 = fTemp19;
		fTempPerm5 = fTemp25;
		fTempPerm6 = fTemp31;
		fTempPerm7 = fTemp37;
		fTempPerm8 = fTemp43;
		fTempPerm9 = fTemp49;
		fTempPerm10 = fTemp55;
		fTempPerm11 = fTemp61;
		fTempPerm12 = fTemp68;
		fTempPerm13 = fTemp75;
		fTempPerm14 = fTemp76;
		fTempPerm15 = fTemp81;
		fTempPerm16 = fTemp82;
		fTempPerm17 = fTemp88;
		fTempPerm18 = fTemp94;
		fTempPerm19 = fTemp100;
		fTempPerm20 = fTemp106;
		fTempPerm21 = fTemp112;
		fTempPerm22 = fTemp118;
		fTempPerm23 = fTemp124;
	}

};

#endif
