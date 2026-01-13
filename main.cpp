#include <string>
#include <cstring>
#include <cstdint>
#include <fstream>
#include <windows.h>

struct LcmsAnalyser
{

    uint32_t field_0x231c;
    uint8_t field_0x22a8;
    LcmsAnalyserStruct field_0xb0;
    int32_t id;
    uint32_t field_0x22a0;
    uint32_t field_0x22a4;
    uint32_t field_0x22c0;
    uint8_t field_0x22a9;
};

LcmsAnalyser lcmsanalyser;

int LcmsSaveResultShapefile(char *_pcXmlResultString, int64_t _uiProcessSelectBitField, uint32_t _pcShapefileBaseName, bool _bGlobalShpfile)
{
    std::string filename;
    int len = 0;
    if (*_pcXmlResultString != '\0')
    {

        while (_pcXmlResultString[len] != '\0')
        {
            len++;
        }
    }
    filename.assign(_pcXmlResultString, len);
    int rc = ExportResultsToShapefile(lcmsanalyser, filename, _pcShapefileBaseName, _uiProcessSelectBitField, _bGlobalShpfile);
    if (rc == 100000)
    {
        return 0;
    }
    if (rc == 0x186a1)
    {
        return 0xd;
    }
    if (rc == 0x186bb)
    {
        return 0x11;
    }
    if (rc == 0x186cb)
    {
        rc = 0x11;
    }
    return rc;
}

struct StateBlob608
{
    uint8_t pad[0x138];
    double vec[37];
};

typedef struct Rec20
{
    uint32_t a0;      // 0x00
    uint32_t a4;      // 0x04
    uint32_t a8;      // 0x08
    uint8_t c;        // 0x0C
    uint8_t d;        // 0x0D
    uint16_t pad0E;   // 0x0E
    uint32_t a10;     // 0x10
    uint32_t unk14;   // 0x14 (not written here)
    uint32_t enabled; // 0x18 (set to 1)
    int32_t id;       // 0x1C (match field_0xb8)
} Rec20;              // 0x20 bytes

struct internalStuctToStateOwner
{
    int32_t field_0x13dc;
    int32_t field_0x13e0;
    int32_t field_0x2c5c;
    uint32_t geometricparamstatus;
    int32_t field_0x2c64;
    int32_t field_0x2c68;
    uint32_t lcmsinsoxtscalibparamstatus;
    int32_t field_0x2c70;
    char field_0x2c7c;
    char field_0x1d58[0x400];

    uint8_t snap_0x2f38[0x4];
    uint32_t snap_ver_0x2f3c;

    uint32_t magic_0x306c;
    uint64_t d0_0x3070;
    uint64_t d1_0x3078;
    uint64_t d2_0x3080;

    uint8_t blk2_0x3198[0x4];
    uint32_t blk2_ver_0x319c;
    uint8_t blk3_0x3264[0x4];
    uint32_t blk3_ver_0x3264;
    uint8_t blk4_0x3328[0x4];
    uint32_t blk4_ver_0x3328;

    sLcmsGeometricParam lcmsgeometricparams;

    sLcmsInsOxtsCalibParam lcmsinsoxtscalibparams;

    int32_t flag_0x3b40;
    int32_t status_0x3b70;
    CRITICAL_SECTION crit_0x3b78;

    int64_t field_0x4030;
};

struct StateOwner
{
    uint32_t ready;
    internalStuctToStateOwner field_0x60;
    CRITICAL_SECTION critSection;
};
struct Rec112
{
    uint32_t id;
    uint32_t pad[261];
    StateOwner *stateOwner;

}; // 0x448

struct Rec200
{
    uint64_t qword0;
    uint64_t qword8;
}; // 0x10
struct LcmsAnalyserStruct
{
    Rec20 *begin;
    Rec20 *end;

    Rec112 *begin112;
    Rec112 *end112;
};

int ExportResultsToShapefile(LcmsAnalyser &analyser, std::string &__pcXmlResultString, uint32_t _pcShapefileBaseName, int64_t _uiProcessSelectBitField, bool _bGlobalShpfile)
{

    StateBlob608 stateBlob;
    ShapeFile ShapeFile;

    if (__pcXmlResultString.length() == 0)
    {
        __pcXmlResultString.clear();
    }

    int rc = PrepareOrValidateState(analyser.field_0xb0, analyser.id, analyser.field_0x22a0,
                                    analyser.field_0x22a4, analyser.field_0x22c0, analyser.field_0x22a8, analyser.field_0x22a9, analyser.field_0x231c);
    if (rc == 0x26930)
    {

        rc = GetAndApplyGeometricParamsBlob(analyser.field_0xb0, analyser.id, &stateBlob);
        if (rc == 0x26930)
        {

            for (int i = 0; i < 3; i++)
            {
                if (stateBlob.vec[i] == -1e9)
                {
                    stateBlob.vec[0] = 0.0;
                    stateBlob.vec[1] = 0.0;
                    stateBlob.vec[2] = 0.0;

                    rc = GetAndApplyGeometricParamsBlob(analyser.field_0xb0, analyser.id, &stateBlob);
                    if (rc != 0x26930)
                    {
                        break;
                    }
                    break;
                }
            }
        }
    }

    if (rc != 0x26930 && rc != 100000)
    {
        __pcXmlResultString.clear();
    }

    initializeShapeFile(ShapeFile, analyser.field_0xb0);

    rc = ConfigureAndLoadResultsXML(
        ShapeFile,
        __pcXmlResultString,
        analyser->id,
        analyser->field3810_0xeec,
        analyser->field_0xaf10,
        _bGlobalShpfile,
        analyser->field_0x2298);
    if (rc == 170000)
    {
        ExportToShapeFile(
            ShapeFile,
            _pcShapefileBaseName,
            _uiProcessSelectBitField);
    }
    ~ShapeFile(ShapeFile);
}

bool LoadAltCalib(internalStuctToStateOwner &s, char Filepathcalib[1024])
{
    Filepathcalib[0] = '\0';

    // override mode
    if (s.field_0x2c7c != '\0')
    {
        snprintf(Filepathcalib, 1024, "%s\\%s",
                 s.field_0x2c7d, s.field_0x2d81);
        return true;
    }

    // default mode: read AlternateCalibParam.cfg
    char cfgPathA[1024];
    snprintf(cfgPathA, 1024, "%s\\AlternateCalibParam.cfg", s.field_0x1d58);

    std::wstring cfgPathW;
    to_wstring_cp(cfgPathW, std::string(cfgPathA), 65001);

    std::ifstream in;
    in.rdbuf()->open(cfgPathW.c_str(), std::ios::in);
    if (!in.is_open())
        return false;

    char target[256];
    snprintf(target, 256, "LcmsCalibResults_%s_%s",
             s.field_0x22f2, s.field_0x23d2);

    bool found = false;
    std::string line;
    std::string chosen;

    while (std::getline(in, line))
    {
        // strip leading whitespace
        auto p = line.find_first_not_of(" \t\r\n");
        if (p == std::string::npos)
            continue;
        if (line[p] == '%')
            continue; // whole-line comment

        // strip inline comment
        auto c = line.find('%');
        if (c != std::string::npos)
            line.resize(c);

        char key[1024] = {0};
        char val[1024] = {0};

        int n = sscanf(line.c_str(), "%1023s %1023s", key, (unsigned)sizeof(key), val, (unsigned)sizeof(val));
        if (n < 2)
            continue;

        size_t tlen = strlen(target);
        if (tlen && memcmp(target, key, tlen) == 0)
        {
            found = true;
            chosen = val; // last match wins
        }
    }

    in.close();

    if (!found)
        return false;

    snprintf(Filepathcalib, 1024, "%s\\%s", s.field_0x1d58, chosen.c_str());
    return true;
}

struct sLcmsImuCalibParam
{

    static const int ciImuCalibParamVersion = 2; // Version of this structure

    unsigned int uiCalibrationId;
    int iVersion;
    char acCalibTimeAndDate[30]; // Time and date "YYYY/MM/DD HH:MM:SS.dddd"
    char acSerialNumber[8];
    double adGyroBiais_XYZ[3]; // degrees

    char chReserve[128];
};

#pragma pack(push, 8)

struct sLcmsGeometricParam
{

    static const int ciGeometricParamVersion = 2; // Version of this structure

    unsigned int uiCalibrationId;
    int iVersion;
    double adE_VIl_Rxyz[3];
    double adE_VIl_Txyz[3];
    double adE_VIr_Rxyz[3];
    double adE_VIr_Txyz[3];
    double adE_FlFr_Rxyz[3];
    double adE_FlFr_Txyz[3];
    double adE_FlLl_Rxyz[3];
    double adE_FlLl_Txyz[3];
    double adE_FrLr_Rxyz[3];
    double adE_FrLr_Txyz[3];
    double adE_VFr_Rxyz[3];
    double adE_VFr_Txyz[3];
    double dTrackWidth_mm;
    int iEncoderSide; // 0->Left; 1->Right
    float fV_NominalHeight_mm;
    double adE_VA1_Txyz[3];

    char chReserve[272];
};

struct sLcmsInsOxtsCalibParam
{
    static const int ciInsOxtsCalibParamVersion = 3; // Version of this structure

    int iVersion;
    unsigned int uiCalibrationId;

    double adE_VO_Rxyz[3];
    double adE_VO_Txyz[3];

    double adGyroBiais_XYZ[3]; // degrees

    unsigned int uiDeviceSerialNumber;

    char chReserve[224];
};

[[noreturn]] static void ThrowParse(int code)
{
    // matches ThrowParseError(&local_xxx, ThrowInfo*)
    throw code;
}

static const char *ReqText(tinyxml2::XMLElement *parent, const char *tag)
{
    auto *e = parent->FirstChildElement(tag);
    if (!e)
        ThrowParse(5);
    const char *t = e->GetText();
    if (!t)
        ThrowParse(5);
    return t;
}

static tinyxml2::XMLElement *ReqElem(tinyxml2::XMLElement *parent, const char *tag)
{
    auto *e = parent->FirstChildElement(tag);
    if (!e)
        ThrowParse(5);
    return e;
}

#include "tinyxml2.h"
#include <vector>
int ParseStateFromDoc(tinyxml2::XMLDocument &doc,
                      sLcmsGeometricParam *lcmsgeometricparams,
                      uint32_t *geometricparamstatus,
                      std::vector<sLcmsImuCalibParam> &lcmsimucalibparams,
                      sLcmsInsOxtsCalibParam *lcmsinsoxtscalibparams,
                      uint32_t *insoxtcalibstatus)
{
    memset(lcmsgeometricparams, 0, 0x260);
    lcmsgeometricparams->iVersion = 2;
    memset(lcmsinsoxtscalibparams, 0, 0x138);
    *(uint32_t *)lcmsinsoxtscalibparams = 3;
    *geometricparamstatus = 0;
    *insoxtcalibstatus = 0;
    tinyxml2::XMLElement *node;
    tinyxml2::XMLElement *node2;
    tinyxml2::XMLElement *root = doc.RootElement();
    if (root != 0)
    {
        node = root->FirstChildElement("DataFormat");
        if (node != 0)
        {
            const char *text = node->GetText();
            if (text == 0)
                throw std::runtime_error("DataFormat text missing");
            // DataFormat needs to be 1
            node = root->FirstChildElement("LcmsGeometricParam");
            if (node != 0)
            {
                node2 = node->FirstChildElement("DataFormat");
                if (node2 != 0)
                {
                    const char *text2 = node2->GetText();
                    if (text2 == 0)
                        throw std::runtime_error("LcmsGeometricParam/DataFormat text missing");
                    int df = atoi(text2);
                    if (df > 1)
                    {
                        throw std::runtime_error("Unsupported LcmsGeometricParam/DataFormat > 1");
                    }
                }
                node2 = node->FirstChildElement("CalibrationId");
                uint32_t calibId = 0;
                if (!node2 || node2->QueryUnsignedText(&calibId) != tinyxml2::XML_SUCCESS)
                {
                    throw std::runtime_error("LcmsGeometricParam/CalibrationId missing or invalid");
                }
                lcmsgeometricparams->uiCalibrationId = calibId;
                node2 = node->FirstChildElement("E_VIl");
                if (node2 != 0)
                {
                    node2->FirstChildElement("Rx")->QueryDoubleText(&((double *)lcmsgeometricparams->adE_VIl_Rxyz)[0]);
                    node2->FirstChildElement("Ry")->QueryDoubleText(&((double *)lcmsgeometricparams->adE_VIl_Rxyz)[1]);
                    node2->FirstChildElement("Rz")->QueryDoubleText(&((double *)lcmsgeometricparams->adE_VIl_Rxyz)[2]);
                    node2->FirstChildElement("Tx")->QueryDoubleText(&((double *)lcmsgeometricparams->adE_VIl_Txyz)[0]);
                    node2->FirstChildElement("Ty")->QueryDoubleText(&((double *)lcmsgeometricparams->adE_VIl_Txyz)[1]);
                    node2->FirstChildElement("Tz")->QueryDoubleText(&((double *)lcmsgeometricparams->adE_VIl_Txyz)[2]);
                }
                node2 = node->FirstChildElement("E_VIr");
                if (node2 != 0)
                {
                    node2->FirstChildElement("Rx")->QueryDoubleText(&((double *)lcmsgeometricparams->adE_VIr_Rxyz)[0]);
                    node2->FirstChildElement("Ry")->QueryDoubleText(&((double *)lcmsgeometricparams->adE_VIr_Rxyz)[1]);
                    node2->FirstChildElement("Rz")->QueryDoubleText(&((double *)lcmsgeometricparams->adE_VIr_Rxyz)[2]);
                    node2->FirstChildElement("Tx")->QueryDoubleText(&((double *)lcmsgeometricparams->adE_VIr_Txyz)[0]);
                    node2->FirstChildElement("Ty")->QueryDoubleText(&((double *)lcmsgeometricparams->adE_VIr_Txyz)[1]);
                    node2->FirstChildElement("Tz")->QueryDoubleText(&((double *)lcmsgeometricparams->adE_VIr_Txyz)[2]);
                }
                node2 = node->FirstChildElement("E_FlFr");
                if (node2 != 0)
                {
                    node2->FirstChildElement("Rx")->QueryDoubleText(&((double *)lcmsgeometricparams->adE_FlFr_Rxyz)[0]);
                    node2->FirstChildElement("Ry")->QueryDoubleText(&((double *)lcmsgeometricparams->adE_FlFr_Rxyz)[1]);
                    node2->FirstChildElement("Rz")->QueryDoubleText(&((double *)lcmsgeometricparams->adE_FlFr_Rxyz)[2]);
                    node2->FirstChildElement("Tx")->QueryDoubleText(&((double *)lcmsgeometricparams->adE_FlFr_Txyz)[0]);
                    node2->FirstChildElement("Ty")->QueryDoubleText(&((double *)lcmsgeometricparams->adE_FlFr_Txyz)[1]);
                    node2->FirstChildElement("Tz")->QueryDoubleText(&((double *)lcmsgeometricparams->adE_FlFr_Txyz)[2]);
                }
                node2 = node->FirstChildElement("E_FlLl");
                if (node2 != 0)
                {
                    node2->FirstChildElement("Rx")->QueryDoubleText(&((double *)lcmsgeometricparams->adE_FlLl_Rxyz)[0]);
                    node2->FirstChildElement("Ry")->QueryDoubleText(&((double *)lcmsgeometricparams->adE_FlLl_Rxyz)[1]);
                    node2->FirstChildElement("Rz")->QueryDoubleText(&((double *)lcmsgeometricparams->adE_FlLl_Rxyz)[2]);
                    node2->FirstChildElement("Tx")->QueryDoubleText(&((double *)lcmsgeometricparams->adE_FlLl_Txyz)[0]);
                    node2->FirstChildElement("Ty")->QueryDoubleText(&((double *)lcmsgeometricparams->adE_FlLl_Txyz)[1]);
                    node2->FirstChildElement("Tz")->QueryDoubleText(&((double *)lcmsgeometricparams->adE_FlLl_Txyz)[2]);
                }
                node2 = node->FirstChildElement("E_FrLr");
                if (node2 != 0)
                {
                    node2->FirstChildElement("Rx")->QueryDoubleText(&((double *)lcmsgeometricparams->adE_FrLr_Rxyz)[0]);
                    node2->FirstChildElement("Ry")->QueryDoubleText(&((double *)lcmsgeometricparams->adE_FrLr_Rxyz)[1]);
                    node2->FirstChildElement("Rz")->QueryDoubleText(&((double *)lcmsgeometricparams->adE_FrLr_Rxyz)[2]);
                    node2->FirstChildElement("Tx")->QueryDoubleText(&((double *)lcmsgeometricparams->adE_FrLr_Txyz)[0]);
                    node2->FirstChildElement("Ty")->QueryDoubleText(&((double *)lcmsgeometricparams->adE_FrLr_Txyz)[1]);
                    node2->FirstChildElement("Tz")->QueryDoubleText(&((double *)lcmsgeometricparams->adE_FrLr_Txyz)[2]);
                }
                node2 = node->FirstChildElement("E_VFr");
                if (node2 != 0)
                {
                    node2->FirstChildElement("Rx")->QueryDoubleText(&((double *)lcmsgeometricparams->adE_VFr_Rxyz)[0]);
                    node2->FirstChildElement("Ry")->QueryDoubleText(&((double *)lcmsgeometricparams->adE_VFr_Rxyz)[1]);
                    node2->FirstChildElement("Rz")->QueryDoubleText(&((double *)lcmsgeometricparams->adE_VFr_Rxyz)[2]);
                    node2->FirstChildElement("Tx")->QueryDoubleText(&((double *)lcmsgeometricparams->adE_VFr_Txyz)[0]);
                    node2->FirstChildElement("Ty")->QueryDoubleText(&((double *)lcmsgeometricparams->adE_VFr_Txyz)[1]);
                    node2->FirstChildElement("Tz")->QueryDoubleText(&((double *)lcmsgeometricparams->adE_VFr_Txyz)[2]);
                }
                node2 = node->FirstChildElement("TrackWidth_mm");

                if (node2 != 0)
                {
                    node2->QueryDoubleText(&(lcmsgeometricparams->dTrackWidth_mm));
                }
                node2 = node->FirstChildElement("EncoderSide");

                const char *t = node2->GetText();
                if (!t)
                    throw std::runtime_error("EncoderSide text missing");

                lcmsgeometricparams->iEncoderSide = (std::strncmp(t, "Left", 5) == 0) ? 0u : 1u;
                float h = -1e9f;
                node2 = node->FirstChildElement("V_NominalHeight_mm");
                if (const char *t = node2->GetText())
                {
                    h = (float)std::atof(t);
                }
                lcmsgeometricparams->fV_NominalHeight_mm = h;

                node2 = node->FirstChildElement("E_VA1");
                if (node2 == 0)
                {
                    lcmsgeometricparams->adE_VA1_Txyz[0] = 0.0;
                    lcmsgeometricparams->adE_VA1_Txyz[1] = 0.0;
                    lcmsgeometricparams->adE_VA1_Txyz[2] = 0.0;
                }
                else
                {
                    node2->FirstChildElement("Tx")->QueryDoubleText(&((double *)lcmsgeometricparams->adE_VA1_Txyz)[0]);
                    node2->FirstChildElement("Ty")->QueryDoubleText(&((double *)lcmsgeometricparams->adE_VA1_Txyz)[1]);
                    node2->FirstChildElement("Tz")->QueryDoubleText(&((double *)lcmsgeometricparams->adE_VA1_Txyz)[2]);
                }

                *geometricparamstatus = 1;
            }

            lcmsimucalibparams.reserve(2);

            for (auto *node2 = root->FirstChildElement("LcmsImuCalibParam");
                 node2 != nullptr;
                 node2 = node2->NextSiblingElement("LcmsImuCalibParam"))
            {
                sLcmsImuCalibParam r{};
                r.iVersion = sLcmsImuCalibParam::ciImuCalibParamVersion;

                // DataFormat: required, must be <= 1
                {
                    const char *df = ReqText(node2, "DataFormat");
                    int df_i = (int)std::atof(df); // matches binary (atof then (int))
                    if (df_i > 1)
                        ThrowParse(7);
                }

                // CalibrationId: required, parsed as %u
                {
                    const char *id = ReqText(node2, "CalibrationId");
                    // binary uses scanf("%u", &local_118) without checking return
                    r.uiCalibrationId = (uint32_t)std::strtoul(id, nullptr, 10);
                }

                // CalibDateAndTime: required, copied into 30 bytes
                {
                    const char *dt = ReqText(node2, "CalibDateAndTime");
                    std::strncpy(r.acCalibTimeAndDate, dt, sizeof(r.acCalibTimeAndDate) - 1);
                    r.acCalibTimeAndDate[sizeof(r.acCalibTimeAndDate) - 1] = '\0';
                }

                // SerialNumber: required, copied into 8 bytes
                {
                    const char *sn = ReqText(node2, "SerialNumber");
                    std::strncpy(r.acSerialNumber, sn, sizeof(r.acSerialNumber) - 1);
                    r.acSerialNumber[sizeof(r.acSerialNumber) - 1] = '\0';
                }

                // GyroBias_deg_s: required with X/Y/Z required
                {
                    auto *bias = ReqElem(node2, "GyroBias_deg_s");
                    r.adGyroBiais_XYZ[0] = std::atof(ReqText(bias, "X"));
                    r.adGyroBiais_XYZ[1] = std::atof(ReqText(bias, "Y"));
                    r.adGyroBiais_XYZ[2] = std::atof(ReqText(bias, "Z"));
                }

                lcmsimucalibparams.push_back(r);
            }

            node = root->FirstChildElement("LcmsInsOxtsCalibParam");
            if (node != 0)
            {
                sLcmsInsOxtsCalibParam r{};
                r.iVersion = sLcmsInsOxtsCalibParam::ciInsOxtsCalibParamVersion;
                // DataFormat: required, must be <= 1
                {
                    const char *df = ReqText(node, "DataFormat");
                    int df_i = (int)std::atof(df); // matches binary (atof then (int))
                    if (df_i > 1)
                        ThrowParse(9);
                }
                // CalibrationId: required, parsed as %u
                {
                    const char *id = ReqText(node, "CalibrationId");
                    // binary uses scanf("%u", &local_118) without checking return
                    r.uiCalibrationId = (uint32_t)std::strtoul(id, nullptr, 10);
                }
                // Serial Number
                {
                    const char *sn = ReqText(node, "SerialNumber");
                    r.uiDeviceSerialNumber = (uint32_t)std::strtoul(sn, nullptr, 10);
                }
                // GyroBias_deg_s: required with X/Y/Z required
                {
                    auto *bias = ReqElem(node, "GyroBias_deg_s");
                    if (!bias)
                    {
                        r.adGyroBiais_XYZ[0] = 0.0;
                        r.adGyroBiais_XYZ[1] = 0.0;
                        r.adGyroBiais_XYZ[2] = 0.0;
                    }
                    r.adGyroBiais_XYZ[0] = std::atof(ReqText(bias, "X"));
                    r.adGyroBiais_XYZ[1] = std::atof(ReqText(bias, "Y"));
                    r.adGyroBiais_XYZ[2] = std::atof(ReqText(bias, "Z"));
                }
                // E_VO
                {
                    auto *e_vo = ReqElem(node, "E_VO");
                    // Rx Ry Rz Tx Ty Tz
                    e_vo->FirstChildElement("Rx")->QueryDoubleText(&((double *)r.adE_VO_Rxyz)[0]);
                    e_vo->FirstChildElement("Ry")->QueryDoubleText(&((double *)r.adE_VO_Rxyz)[1]);
                    e_vo->FirstChildElement("Rz")->QueryDoubleText(&((double *)r.adE_VO_Rxyz)[2]);
                    e_vo->FirstChildElement("Tx")->QueryDoubleText(&((double *)r.adE_VO_Txyz)[0]);
                    e_vo->FirstChildElement("Ty")->QueryDoubleText(&((double *)r.adE_VO_Txyz)[1]);
                    e_vo->FirstChildElement("Tz")->QueryDoubleText(&((double *)r.adE_VO_Txyz)[2]);
                }
                *lcmsinsoxtscalibparams = r;
            }
        }
    }
    return 0; // success
}

uint32_t LoadStateBlobFromFile(const char &path,
                               sLcmsGeometricParam &lcmsgeometricparams,
                               uint32_t &geometricparamstatus,
                               std::vector<sLcmsImuCalibParam> *lcmsimucalibparams, // points to 2 qwords
                               sLcmsInsOxtsCalibParam &lcmsinsoxtscalibparams,      // or struct
                               uint32_t &insoxtcalibstatus)
{
    if (!path)
        return 2;

    geometricparamstatus = 0;
    memset(&lcmsgeometricparams, 0, 0x260);
    *(uint32_t *)((uint8_t *)&lcmsgeometricparams + 4) = 2;

    if (!lcmsimucalibparams->empty())
        (*lcmsimucalibparams)[1] = (*lcmsimucalibparams)[0];

    insoxtcalibstatus = 0;
    memset(&lcmsinsoxtscalibparams, 0, 0x138);
    *(uint32_t *)&lcmsinsoxtscalibparams = 3;

    tinyxml2::XMLDocument doc;
    if (doc.LoadFile(&path) != tinyxml2::XML_SUCCESS)
        return 3;

    int rc = ParseStateFromDoc(doc, &lcmsgeometricparams, &geometricparamstatus, &lcmsimucalibparams, &lcmsinsoxtscalibparams, &insoxtcalibstatus);
    doc.Clear();
    return rc;
}

int LoadStateBlobFromFastFile(
    internalStuctToStateOwner &field_0x60,
    int *outParams)
{
    std::vector<sLcmsImuCalibParam> vec;
    std::string path;
    char FilePathCalib[1024];
    LoadAltCalib(field_0x60, FilePathCalib);

    int rc = LoadStateBlobFromFile(*FilePathCalib, field_0x60.lcmsgeometricparams, field_0x60.geometricparamstatus, &vec, field_0x60.lcmsinsoxtscalibparams, field_0x60.lcmsinsoxtscalibparamstatus);
    if (rc == 0)
    {

        // --------------------------------------------------------------------
        // Build two target serial strings (8 bytes + '\0') from packed fields.
        // Ghidra shows two parallel stack areas stepping by 9 bytes, twice.
        // --------------------------------------------------------------------
        char targetSerial[2][9] = {}; // 2 slots × (8 chars + null)

        // field_0x2200 acts like an enable flag per slot (2 devices)
        // field_0x2552 is the source storage for the 8-byte serial per slot
        for (int slot = 0; slot < 2; ++slot)
        {
            if (field_0x60.imu_enabled[slot])
            {
                // copy exactly 8 bytes then add '\0'
                std::memcpy(targetSerial[slot], field_0x60.imu_serial_raw[slot], 8);
                targetSerial[slot][8] = '\0';
            }
            else
            {
                targetSerial[slot][0] = '\0';
            }
        }

        // --------------------------------------------------------------------
        // For each enabled slot, scan loaded IMU records and match by SerialNumber.
        // SerialNumber is at offset 0x26 inside the 200-byte record (acSerialNumber[8]).
        // If found, copy the whole record into s.imu_selected[slot] (200 bytes)
        // and set status flag s.imu_found[slot] = 1.
        // --------------------------------------------------------------------
        for (int slot = 0; slot < 2; ++slot)
        {
            if (!field_0x60.imu_enabled[slot])
                continue;

            field_0x60.imu_found[slot] = 0;

            for (const auto &rec : vec)
            {
                // rec.acSerialNumber is 8 chars + '\0' in your struct model
                if (std::strcmp(targetSerial[slot], rec.acSerialNumber) == 0)
                {
                    field_0x60.imu_selected[slot] = rec; // full 200-byte copy
                    field_0x60.imu_found[slot] = 1;
                    break;
                }
            }
        }
    }
    else
    {
        // local_1ec8 = 0x31156
        field_0x60.lastError = 0x31156;
    }

    // In real C++ this is automatic; in the binary they operator_delete() the buffer.
    // imuList destructor frees memory here.

    // ---- outFlags update (matches: if local_1ec8 == 0x31128 then set 1 or 2) ----
    if (field_0x60.lastError == 0x31128)
    {
        *outParams = 1;
        if (!field_0x60.someBool_bVar5)
        { // you called it bVar5 in decompile
            *outParams = 2;
        }
    }

    // ---- logging ----
    char logbuf[1024];
    std::snprintf(logbuf, sizeof(logbuf),
                  "%07d LoadCalibParamFromAlternateFile : AlternateCalibLoaded=%d, PathName=%s",
                  field_0x60.lastError, (int)field_0x60.alternateCalibLoadedFlag, FilePathCalib);
    Log(field_0x60, logbuf);

    return rc;
}

#include <string>
#include <windows.h>`
void to_wstring_cp(std::wstring &out, const std::string &s, UINT codepage)
{
    out.clear();
    if (s.empty())
        return;

    int needed = MultiByteToWideChar(codepage, 0, s.data(), (int)s.size(), nullptr, 0);
    if (needed <= 0)
        return;

    out.resize(needed);
    MultiByteToWideChar(codepage, 0, s.data(), (int)s.size(), out.data(), needed);
}

std::wstring to_wstring_cp(const std::string &s, UINT codepage /*= CP_UTF8 etc*/)
{
    if (s.empty())
        return {};

    int needed = MultiByteToWideChar(
        codepage, 0,
        s.data(), (int)s.size(),
        nullptr, 0);
    if (needed <= 0)
        return {};

    std::wstring w;
    w.resize(needed);

    MultiByteToWideChar(
        codepage, 0,
        s.data(), (int)s.size(),
        w.data(), needed);

    return w;
}
struct astruct_5
{
    int field540_0x21c;               // “ready” flag
    std::uint32_t field_0x10f0;       // status dword
    std::uint8_t field_0x1100[0x260]; // geometric param blob storage (608 bytes)
    std::uint32_t field_0x10f8;
    std::uint32_t field_0x10fc; // insoxt param status

    // source block for param_2 copy:
    std::uint8_t field_0x1360[0x190]; // covers 0x1360..0x14ef (inclusive)
                                      // blob storage for insoxt params begins at 0x14f0 in the real layout
    // We'll model it as an array of the exact copied size.
    std::uint8_t field_0x14f0[0x138];
};

std::uint64_t FUN_183c8e400(astruct_5 *ctx,
                            sLcmsInsOxtsCalibParam *outParams,
                            std::uint32_t *outStatus)
{
    if (!outStatus)
        return kNotReady; // defensive
    *outStatus = 0;

    if (!ctx || !outParams)
        return kNotReady;

    if (ctx->field540_0x21c == 0)
        return kNotReady;

    // Matches the unrolled qword copy (total 0x138 bytes)
    std::memcpy(outParams, ctx->field_0x14f0, 0x138);

    *outStatus = ctx->field_0x10fc;
    return kOK;
}
std::uint64_t FUN_183c8e2b0(astruct_5 *ctx, astruct_7 *outDst, std::uint64_t *outFlags64)
{
    if (outFlags64)
        *outFlags64 = 0;
    if (!ctx || !outDst || !outFlags64)
        return kNotReady;
    if (ctx->field540_0x21c == 0)
        return kNotReady;

    std::memcpy(outDst, ctx->field_0x1360, 0x190);

    // write two u32s into the 64-bit output
    auto *out32 = reinterpret_cast<std::uint32_t *>(outFlags64);
    out32[0] = ctx->field_0x10f4;
    out32[1] = ctx->field_0x10f8;

    return kOK;
}

std::uint64_t FUN_183c8e1f0(astruct_5 *ctx,
                            sLcmsGeometricParam *outGeom,
                            std::uint32_t *outStatus)
{
    if (!outStatus)
        return 0x324b6;
    *outStatus = 0;

    if (!ctx || !outGeom)
        return 0x324b6;

    if (ctx->field540_0x21c == 0)
        return 0x324b6;

    // The decompile is an unrolled copy of ctx->field_0x1100 into *outGeom.
    // This matches behavior and will compile to similar code under -O2/-O3.
    std::memcpy(outGeom, ctx->field_0x1100, 0x260);

    *outStatus = ctx->field_0x10f0;
    return 0x324b0;
}

int LoadStateBlob(internalStuctToStateOwner &field_0x60)
{
    bool fastLoaded = false;

    int local_res8[2] = {0, 0};

    uint32_t rc = LoadStateBlobFromFastFile(
        field_0x60, local_res8);

    int modeHint = local_res8[0];

    if (rc == 0x31128 && modeHint > 0)
    {
        field_0x60.field_0x2c70 = (modeHint == 2) ? 4u : 1u;
    }

    EnterCriticalSection(&p->cs);

    bool ok = false;
    int iVar3 = local_res8[0];
    if (iVar3 == 0 &&
        (bVar1 = bVar2, p->field_0x3b40 != 0) &&
        p->field_0x3b70 == 0x31128 &&
        p->field_0x4030 != 0 &&
        extraout_EAX == 0x31128)
    {
        auto h = *(int64_t *)&p->field_0x4030;

        if (FUN_183c8e1f0(h, &p->lcmsgeometricparams, &p->geometricparamstatus) == 0x324b0 &&
            FUN_183c8e2b0(h, p->_dst, p->found_flags) == 0x324b0 &&
            FUN_183c8e400(h, &p->insoxtcalibparams, &p->lcmsinsoxtscalibparamstatus) == 0x324b0)
        {
            ok = true;
            *(uint32_t *)&p->field_0x2c70 = 2;
        }
    }

    LeaveCriticalSection(&p->cs);

    auto param_1 = p;
    // after leaving critical section:
    if (iVar3 == 0)
    {
        // iVar3 == outFlags from LoadStateBlobFromFastFile()

        if (!bVar1)
        {
            // stage-2 didn't fully load from ctx
            if (extraout_EAX != 0x31128)
                return extraout_EAX;

            auto rc2 = LoadFromCalibFiles(param_1);
            if (rc2 != 0x31128)
                return rc2;

            param_1->field_0x2c70 = 3;
        }
        else
        {
            // stage-2 ok
            if (extraout_EAX != 0x31128)
                return extraout_EAX;
            // no fallback call
        }

        // version upgrade shims
        if (param_1->geometricparamstatus && param_1->lcmsgeometricparams.iVersion < 2)
        {
            param_1->lcmsgeometricparams.fV_NominalHeight_mm = -1e9;
            param_1->lcmsgeometricparams.adE_VA1_Txyz[0] = -1e9;
            param_1->lcmsgeometricparams.adE_VA1_Txyz[1] = -1e9;
            param_1->lcmsgeometricparams.adE_VA1_Txyz[2] = -1e9;
            param_1->lcmsgeometricparams.iVersion = 2;
        }

        if (param_1->found_flags[0] && param_1->_dst[0].iVersion < 2)
            param_1->_dst[0].iVersion = 2;

        // NOTE: this "+2" access means your struct typing for _dst[1] is off
        if (param_1->found_flags[1] &&
            *reinterpret_cast<int *>(reinterpret_cast<char *>(&param_1->_dst[1].iVersion) + 2) < 2)
        {
            *reinterpret_cast<int *>(reinterpret_cast<char *>(&param_1->_dst[1].iVersion) + 2) = 2;
        }

        if (param_1->lcmsinsoxtscalibparamstatus && param_1->insoxtcalibparams.iVersion < 3)
            param_1->insoxtcalibparams.iVersion = 3;
    }
    else
    {
        // special-case mode: still require blob-load success
        if (extraout_EAX != 0x31128)
            return extraout_EAX;
    }

    // final validation / commit
    auto rc3 = SetMD5Checksum(param_1);
    if (rc3 == 0x31128)
        param_1->field_0x2c5c = 1;

    return rc3;

    // allocate rectified buffers
    return 0x31128;
}
uint64_t SetMD5Checksum(internalStuctToStateOwner &p)
{
    std::memset(&p.md5checksum, 0, 0x20); // plus null room
    p.md5checksum[0x20] = 0;

    void *ptrs[4] = {nullptr, nullptr, nullptr, nullptr};
    uint64_t lens[4] = {0, 0, 0, 0};

    if (p.geometricparamstatus)
    {
        ptrs[0] = &p.lcmsgeometricparams;
        lens[0] = 0x260;
    }
    if (p.found_flags[0])
    {
        ptrs[1] = &p._dst[0];
        lens[1] = 200;
    }
    if (p.found_flags[1])
    {
        ptrs[2] = (char *)&p._dst[1].uiCalibrationId + 2;
        lens[2] = 200;
    }
    if (p.lcmsinsoxtscalibparamstatus)
    {
        ptrs[3] = &p.insoxtcalibparams;
        lens[3] = 0x138;
    }

    char *s = (char *)Md5OfBuffers(ptrs, lens, 4);
    if (s)
    {
        strcpy_s((char *)&p.md5checksum, 0x21, s);
        operator_delete[](s);
    }

    p.md5checksum[0x20] = 0;
    return 0x31128;
}

#include <openssl/md5.h>

std::string Md5OfBuffers(const void *const *ptrs, uint32_t *lens, uint32_t count)
{
    MD5_CTX ctx;
    MD5_Init(&ctx);

    for (uint32_t i = 0; i < count; ++i)
    {
        if (lens[i] != 0 && ptrs[i] != nullptr)
        {
            MD5_Update(&ctx, ptrs[i], lens[i]);
        }
    }

    uint8_t digest[16];
    MD5_Final(digest, &ctx);

    return to_hex(digest, 16); // 32 chars
}

struct SectionEntry
{
    int32_t type;
    int32_t slot;
    uint32_t size;
    uint32_t offset;
};

std::uint64_t LoadFromCalibFiles(internalStuctToStateOwner *p)
{
    std::uint64_t rc = 0x31128;

    struct Want
    {
        int32_t type;
        int32_t slot;
        bool slotRequired;
        uint32_t expectedSize;
    };
    const Want wants[4] = {
        {200, 0, false, 0x260},
        {0xCA, 0, false, 0x138},
        {0xC9, 0, true, 200},
        {0xC9, 1, true, 200},
    };

    for (const auto &w : wants)
    {
        // find matching section entry
        const SectionEntry *e = nullptr;
        if (p->field_0x1f68 && p->field_0x1f60 > 0)
        {
            for (int i = 0; i < p->field_0x1f60; ++i)
            {
                const auto &cand = p->field_0x1f68[i];
                if (cand.type != w.type)
                    continue;
                if (w.slotRequired && cand.slot != w.slot)
                    continue;
                e = &cand;
                break;
            }
        }
        if (!e)
            continue;

        // choose destination + present flag
        void *dst = nullptr;
        uint32_t *present = nullptr;

        if (e->type == 200)
        {
            dst = &p->lcmsgeometricparams;
            present = &p->geometricparamstatus;
        }
        else if (e->type == 0xC9)
        {
            if (e->slot < 0 || e->slot > 1)
                continue;
            dst = &p->_dst[e->slot][0];
            present = &p->found_flags[e->slot];
        }
        else if (e->type == 0xCA)
        {
            dst = &p->insoxtcalibparams;
            present = &p->lcmsinsoxtscalibparamstatus;
        }

        if (!dst || !present || e->offset == 0 || e->size == 0)
            continue;

        // size check matches decompile
        if (e->size != w.expectedSize)
        {
            rc = 0x3112c;
            break;
        }

        rc = read_bytes(p, dst, e->offset, e->size);
        if (rc != 0x31128)
            break;

        *present = 1;

        // fixups (kept conceptually; exact field shuffles depend on your struct)
        if (e->type == 0xC9)
        {
            auto *gp = reinterpret_cast<sLcmsGeometricParam *>(dst);
            const char *bytes = reinterpret_cast<const char *>(&gp->iVersion);
            if (bytes[0] == '2' && bytes[1] == '0' && bytes[2] == '1')
            {
                gp->iVersion = 2; // plus the data shuffle you saw
            }
        }

        if (e->type == 0xCA)
        {
            auto *gp = reinterpret_cast<sLcmsGeometricParam *>(dst); // decompile reuses type
            if (gp->uiCalibrationId >= 500)
            {
                p->insoxtcalibparams.uiDeviceSerialNumber = gp->uiCalibrationId;
                p->insoxtcalibparams.iVersion = 3;
            }
        }
    }

    // log/perf
    char buf[128];
    std::snprintf(buf, sizeof(buf), "%07llu ReadCalibParam", (unsigned long long)rc);
    // performancecounter(p, buf);

    return rc;
}

// helper: read from file or memory
static std::uint64_t read_bytes(internalStuctToStateOwner *p, void *dst, uint32_t off, uint32_t sz)
{
    if (p->field976_0x3d0)
    {
        if (std::fseek(p->field976_0x3d0, static_cast<long>(off), SEEK_SET) != 0)
            return ERR_IO;
        size_t got = std::fread(dst, 1, sz, p->field976_0x3d0);
        return (got == sz) ? 0x31128 : ERR_IO;
    }
    if (p->field_0x2b60)
    {
        std::memcpy(dst, reinterpret_cast<void *>(static_cast<std::uintptr_t>(p->field_0x2b60) + off), sz);
        return 0x31128;
    }
    return ERR_IO;
}

int GetAndApplyGeometricParamsBlob(internalStuctToStateOwner &p, StateBlob608 *stateBlob)
{

    if (p.field_0x13dc == 0 && p.field_0x13e0 == 0)
        return 0x31130;

    if (p.field_0x2c5c == 0)
    {
        std::uint64_t rc = LoadStateBlob(p);
        if (rc != 0x31128)
            return rc;
    }

    // Copy exactly 0x260 bytes (608) into lcmsgeometricparams.
    // blob608 is a double array backing that blob. 608 bytes == 76 doubles.
    std::memcpy(&p.lcmsgeometricparams, stateBlob, 0x260);

    p.geometricparamstatus = 1;
    p.field_0x2c70 = 5;

    std::uint64_t rc = SetMD5Checksum(p);
    if (rc != 0x31128)
        p.field_0x2c5c = 0;

    return rc;
}

int SetGeometricParamsFromBlobWrapper(StateOwner *stateOwner, StateBlob608 *stateBlob)
{
    if (stateOwner->ready == 0)

    {
        return 0x222e4;
    }

    EnterCriticalSection(&stateOwner->critSection);
    int rc = SetGeometricParamsFromBlob(&stateOwner->field_0x60, stateBlob);
    LeaveCriticalSection(&stateOwner->critSection);
    if (rc != 0x31128)
    {
        return rc;
    }

    return 140000;
}

int SetGeometricParamsfromBlob(LcmsAnalyserStruct &field_0xb0, int32_t &id, StateBlob608 *stateBlob)
{

    size_t count = ((uint8_t *)field_0xb0.end112 - (uint8_t *)field_0xb0.begin112) / sizeof(Rec112);

    if (count == 0)
        return 0x2693d;

    for (size_t i = 0; i < count; ++i)
    {
        if (field_0xb0.begin112[i].id == id)
        {
            int rc = SetGeometricParamsFromBlobWrapper(field_0xb0.begin112[i].stateOwner, stateBlob);
            return (rc == 140000) ? 0x26930 : rc;
        }
    }
    return 0x2693d;
}
int PrepareOrValidateState(LcmsAnalyserStruct &field_0xb0, int32_t &id, uint32_t &field_0x22a0, uint32_t &field_0x22a4, uint32_t &field_0x22c0, uint8_t &field_0x22a8, uint8_t &field_0x22a9, uint32_t &field_0x231c)
{

    Rec20 *begin = field_0xb0.begin;
    Rec20 *end = field_0xb0.end;

    if (begin == end)
        return 0x26933;

    size_t count = (end - begin) / sizeof(Rec20);
    if (count != 0)
    {
        for (Rec20 *r = begin; r < end; ++r)
        {
            if (r->id == id)
            {
                r->a0 = field_0x22a0;
                r->a4 = field_0x22a4;
                r->a8 = field_0x22c0;
                r->c = field_0x22a8;
                r->d = field_0x22a9;
                r->a10 = field_0x231c;
                r->enabled = 1;
                return 0x26930; // updated
            }
        }
    }
    return 0x2693d;
}
