#ifndef __X2Power_H_
#define __X2Power_H_
#include <string.h>

#include "../../licensedinterfaces/theskyxfacadefordriversinterface.h"
#include "../../licensedinterfaces/sleeperinterface.h"
#include "../../licensedinterfaces/loggerinterface.h"
#include "../../licensedinterfaces/basiciniutilinterface.h"
#include "../../licensedinterfaces/mutexinterface.h"
#include "../../licensedinterfaces/basicstringinterface.h"
#include "../../licensedinterfaces/tickcountinterface.h"
#include "../../licensedinterfaces/modalsettingsdialoginterface.h"
#include "../../licensedinterfaces/x2guiinterface.h"
#include "../../licensedinterfaces/powercontroldriverinterface.h"
#include "../../licensedinterfaces/sberrorx.h"
#include "../../licensedinterfaces/circuitlabels.h"
#include "../../licensedinterfaces/setcircuitlabels.h"
#include "../../licensedinterfaces/serialportparams2interface.h"
#include "../../licensedinterfaces/multiconnectiondeviceinterface.h"

#include "x2focuser.h"
#include "pegasus_PPBAPower.h"
#include "AlpacaServer.h"

#define PARENT_KEY          "PA_PBBA"
#define CHILD_KEY_PORTNAME    "PortName"

#define CHILD_KEY_PWM_PORT6 "PWM_DUTY_6"
#define CHILD_KEY_PWM_PORT7 "PWM_DUTY_7"
#define CHILD_KEY_PORT1_NAME "PORT1_NAME"
#define CHILD_KEY_PORT2_NAME "PORT2_NAME"
#define CHILD_KEY_PORT3_NAME "PORT3_NAME"
#define CHILD_KEY_PORT4_NAME "PORT4_NAME"

#define CHILD_KEY_PORT1_BOOT "PORT1_BOOT"
#define CHILD_KEY_PORT2_BOOT "PORT2_BOOT"
#define CHILD_KEY_PORT3_BOOT "PORT3_BOOT"
#define CHILD_KEY_PORT4_BOOT "PORT4_BOOT"

#define CHILD_KEY_USB2_NAME	"USB_PORT_NAME"

// Optional ASCOM Alpaca server (off by default; settings dialog "Remote control (Alpaca API)"). See ALPACA.md.
#define CHILD_KEY_REST_ENABLED  "RestEnabled"
#define CHILD_KEY_REST_PORT     "RestPort"
#define CHILD_KEY_REST_BIND     "RestBind"
#define CHILD_KEY_REST_TOKEN    "RestToken"
#define REST_DEFAULT_PORT       8768

#if defined(SB_WIN_BUILD)
#define DEF_PORT_NAME                    "COM1"
#elif defined(SB_MAC_BUILD)
#define DEF_PORT_NAME                    "/dev/cu.Bluetooth-Incoming-Port"
#elif defined(SB_LINUX_BUILD)
#define DEF_PORT_NAME                    "/dev/ttyUSB0"
#endif

#if defined(WIN32)
#define __CLASS_ATTRIBUTE__(x)
#else
#define __CLASS_ATTRIBUTE__(x) __attribute__(x)
#endif

class X2PowerControl;

// The power box as an Alpaca Switch (device 0). Switch map: ALPACA.md.
class PPBASwitch : public Alpaca::Device {
public:
    explicit PPBASwitch(X2PowerControl *p) : m_p(p) {}
    std::string deviceType() const override { return "switch"; }
    std::string displayType() const override { return "Switch"; }
    std::string name() override { return "Pegasus Astro PPBA (TheSkyX)"; }
    std::string description() override { return "Pegasus Pocket Powerbox Advance via TheSkyX X2 plugin"; }
    std::string driverInfo() override { return "X2 PegasusPPBA plugin with Alpaca server (tsx-ekos-bridge)"; }
    std::string driverVersion() override;
    int interfaceVersion() override { return 3; }
    std::string uniqueId() override { return "tsx-x2-pegasus-ppba-0"; }
    bool connected() override;
    Alpaca::Reply deviceState() override;
    Alpaca::Reply member(const std::string &m, bool bPut, const Alpaca::Args &a) override;
private:
    X2PowerControl *m_p;
};

class __CLASS_ATTRIBUTE__((weak,visibility("default"))) X2PowerControl : public PowerControlDriverInterface, public ModalSettingsDialogInterface, public X2GUIEventInterface, public CircuitLabelsInterface, public SetCircuitLabelsInterface, public SerialPortParams2Interface, public MultiConnectionDeviceInterface
{
public:
	X2PowerControl( const char* pszDisplayName,
                    const int& nInstanceIndex,
                    SerXInterface						* pSerXIn,
                    TheSkyXFacadeForDriversInterface	* pTheSkyXIn,
                    SleeperInterface					* pSleeperIn,
                    BasicIniUtilInterface				* pIniUtilIn,
                    LoggerInterface						* pLoggerIn,
                    MutexInterface						* pIOMutexIn,
                    TickCountInterface					* pTickCountIn);

    virtual ~X2PowerControl();


public:

	/*!\name DriverRootInterface Implementation
	See DriverRootInterface.*/
	//@{
	virtual DeviceType  deviceType(void) {return DriverRootInterface::DT_POWERCONTROL;}
	virtual int         queryAbstraction(const char* pszName, void** ppVal);
	//@}

	/*!\name DriverInfoInterface Implementation
	See DriverInfoInterface.*/
	//@{
	virtual void        driverInfoDetailedInfo(BasicStringInterface& str) const;
	virtual double      driverInfoVersion(void) const;
	//@}

	/*!\name HardwareInfoInterface Implementation
	See HardwareInfoInterface.*/
	//@{
	virtual void deviceInfoNameShort(BasicStringInterface& str) const;
	virtual void deviceInfoNameLong(BasicStringInterface& str) const;
	virtual void deviceInfoDetailedDescription(BasicStringInterface& str) const;
	virtual void deviceInfoFirmwareVersion(BasicStringInterface& str);
	virtual void deviceInfoModel(BasicStringInterface& str);
	//@}

	/*!\name LinkInterface Implementation
	See LinkInterface.*/
	//@{
	virtual int		establishLink(void);
	virtual int		terminateLink(void);
	virtual bool	isLinked(void) const;
	//@}

	virtual int		initModalSettingsDialog(void){return 0;}
	virtual int		execModalSettingsDialog(void);
	int				execModalSettingsDialogImpl(bool &bRestChanged);
	virtual void	uiEvent(X2GUIExchangeInterface*, const char*);

	//PowerControlDriverInterface
	virtual int		numberOfCircuits(int& nNumber);
	virtual int		circuitState(const int& nIndex, bool& bZeroForOffOneForOn);
	virtual int		setCircuitState(const int& nIndex, const bool& bZeroForOffOneForOn);

    virtual int     circuitLabel (const int &nZeroBasedIndex, BasicStringInterface &str);
    virtual int     setCircuitLabel	(const int &nZeroBasedIndex, const char *str);

    //SerialPortParams2Interface
    virtual void            portName(BasicStringInterface& str) const;
    virtual void            setPortName(const char* szPort);
    virtual unsigned int    baudRate() const            {return 9600;};
    virtual void            setBaudRate(unsigned int)    {};
    virtual bool            isBaudRateFixed() const        {return true;};

    virtual SerXInterface::Parity    parity() const                {return SerXInterface::B_NOPARITY;};
    virtual void                    setParity(const SerXInterface::Parity& parity){};
    virtual bool                    isParityFixed() const        {return true;};

    // MultiConnectionDeviceInterface
    virtual int deviceIdentifier(BasicStringInterface &sIdentifier);
    virtual int isConnectionPossible(const int &nPeerArraySize, MultiConnectionDeviceInterface **ppPeerArray, bool &bConnectionPossible);
    virtual int useResource(MultiConnectionDeviceInterface *pPeer);
    virtual int swapResource(MultiConnectionDeviceInterface *pPeer);

    SerXInterface*  m_pSavedSerX;
    MutexInterface* m_pSavedMutex;

    
private:

	//Standard device driver tools
	TheSkyXFacadeForDriversInterface*	m_pTheSkyXForMounts;
	SleeperInterface*                   m_pSleeper;
	BasicIniUtilInterface*              m_pIniUtil;
	LoggerInterface*                    m_pLogger;
	mutable MutexInterface*             m_pIOMutex;
	TickCountInterface*                 m_pTickCount;

	TheSkyXFacadeForDriversInterface    *GetTheSkyXFacadeForDrivers() { return m_pTheSkyXForMounts; }
	SleeperInterface                    *GetSleeper() { return m_pSleeper; }
	BasicIniUtilInterface               *GetSimpleIniUtil() { return m_pIniUtil; }
	LoggerInterface                     *GetLogger() { return m_pLogger; }
	MutexInterface                      *GetMutex() { return m_pIOMutex; }
	TickCountInterface                  *GetTickCountInterface() { return m_pTickCount; }

    void portNameOnToCharPtr(char* pszPort, const int& nMaxSize) const;

	bool    m_bLinked;
	int	    m_nISIndex;
    
	CPegasusPPBAPower	m_PowerPorts;
    
    std::vector<std::string>    m_sPortNames;

    friend class PPBASwitch;
    // Alpaca API. Runs only while linked (started by establishLink, stopped by terminateLink/destructor),
    // so a plugin instance TSX creates just to list drivers never grabs the port.
    Alpaca::Server  m_Rest;
    PPBASwitch      m_AlpacaDevice{this};
    bool            m_bRestEnabled = false;
    int             m_nRestPort = REST_DEFAULT_PORT;
    std::string     m_sRestBind = "127.0.0.1";
    std::string     m_sRestToken;
    std::string     m_sRestError;
    void            startRestServer();
    void            restLog(const std::string &s);
    // Switch backing store (see ALPACA.md); refreshed from the PPBA at most once a second.
    struct SwitchDef { const char *name; const char *desc; double lo, hi, step; bool writable; };
    static const SwitchDef  kSwitches[];
    static const int        kNumSwitches;
    double          m_dSwitch[16] = {0};
    double          m_dLastRefresh = 0;
    int             refreshSwitches(bool bForce);   // caller holds the mutex
    std::string     switchName(int n);
    std::vector<std::string>    m_IniPortKey = {CHILD_KEY_PORT1_NAME, CHILD_KEY_PORT2_NAME, CHILD_KEY_PORT3_NAME, CHILD_KEY_PORT4_NAME, CHILD_KEY_USB2_NAME};
};

#endif // __X2Power_H_
