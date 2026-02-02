/**
  ******************************************************************************
  * @file    usbd_cdc.c
  * @author  MCD Application Team
  * @brief   This file provides the high layer firmware functions to manage the
  *          following functionalities of the USB CDC Class:
  *           - Initialization and Configuration of high and low layer
  *           - Enumeration as CDC Device (and enumeration for each implemented memory interface)
  *           - OUT/IN data transfer
  *           - Command IN transfer (class requests management)
  *           - Error management
  *
  *  @verbatim
  *
  *          ===================================================================
  *                                CDC Class Driver Description
  *          ===================================================================
  *           This driver manages the "Universal Serial Bus Class Definitions for Communications Devices
  *           Revision 1.2 November 16, 2007" and the sub-protocol specification of "Universal Serial Bus
  *           Communications Class Subclass Specification for PSTN Devices Revision 1.2 February 9, 2007"
  *           This driver implements the following aspects of the specification:
  *             - Device descriptor management
  *             - Configuration descriptor management
  *             - Enumeration as CDC device with 2 data endpoints (IN and OUT) and 1 command endpoint (IN)
  *             - Requests management (as described in section 6.2 in specification)
  *             - Abstract Control Model compliant
  *             - Union Functional collection (using 1 IN endpoint for control)
  *             - Data interface class
  *
  *           These aspects may be enriched or modified for a specific user application.
  *
  *            This driver doesn't implement the following aspects of the specification
  *            (but it is possible to manage these features with some modifications on this driver):
  *             - Any class-specific aspect relative to communication classes should be managed by user application.
  *             - All communication classes other than PSTN are not managed
  *
  *  @endverbatim
  *
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2015 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under Ultimate Liberty license
  * SLA0044, the "License"; You may not use this file except in compliance with
  * the License. You may obtain a copy of the License at:
  *                      www.st.com/SLA0044
  *
  ******************************************************************************
  */

/* BSPDependencies
- "stm32xxxxx_{eval}{discovery}{nucleo_144}.c"
- "stm32xxxxx_{eval}{discovery}_io.c"
EndBSPDependencies */

/* Includes ------------------------------------------------------------------*/
#include "usbd_cdc.h"
#include "usbd_ctlreq.h"


/** @addtogroup STM32_USB_DEVICE_LIBRARY
  * @{
  */


/** @defgroup USBD_CDC
  * @brief usbd core module
  * @{
  */

/** @defgroup USBD_CDC_Private_TypesDefinitions
  * @{
  */
/**
  * @}
  */


/** @defgroup USBD_CDC_Private_Defines
  * @{
  */
/**
  * @}
  */


/** @defgroup USBD_CDC_Private_Macros
  * @{
  */

/**
  * @}
  */


/** @defgroup USBD_CDC_Private_FunctionPrototypes
  * @{
  */


static uint8_t  USBD_CDC_Init(USBD_HandleTypeDef *pdev,
                              uint8_t cfgidx);

static uint8_t  USBD_CDC_DeInit(USBD_HandleTypeDef *pdev,
                                uint8_t cfgidx);

static uint8_t  USBD_CDC_Setup(USBD_HandleTypeDef *pdev,
                               USBD_SetupReqTypedef *req);

static uint8_t  USBD_CDC_DataIn(USBD_HandleTypeDef *pdev,
                                uint8_t epnum);

static uint8_t  USBD_CDC_DataOut(USBD_HandleTypeDef *pdev,
                                 uint8_t epnum);

static uint8_t  USBD_CDC_EP0_RxReady(USBD_HandleTypeDef *pdev);

static uint8_t  *USBD_CDC_GetFSCfgDesc(uint16_t *length);

static uint8_t  *USBD_CDC_GetHSCfgDesc(uint16_t *length);

static uint8_t  *USBD_CDC_GetOtherSpeedCfgDesc(uint16_t *length);

static uint8_t  *USBD_CDC_GetOtherSpeedCfgDesc(uint16_t *length);

uint8_t  *USBD_CDC_GetDeviceQualifierDescriptor(uint16_t *length);

/* USB Standard Device Descriptor */
__ALIGN_BEGIN static uint8_t USBD_CDC_DeviceQualifierDesc[USB_LEN_DEV_QUALIFIER_DESC] __ALIGN_END =
{
  USB_LEN_DEV_QUALIFIER_DESC,
  USB_DESC_TYPE_DEVICE_QUALIFIER,
  0x00,
  0x02,
  0x00,
  0x00,
  0x00,
  0x40,
  0x01,
  0x00,
};

/**
  * @}
  */

/** @defgroup USBD_CDC_Private_Variables
  * @{
  */


/* CDC interface class callbacks structure */
USBD_ClassTypeDef  USBD_CDC =
{
  USBD_CDC_Init,
  USBD_CDC_DeInit,
  USBD_CDC_Setup,
  NULL,                 /* EP0_TxSent, */
  USBD_CDC_EP0_RxReady,
  USBD_CDC_DataIn,
  USBD_CDC_DataOut,
  NULL,
  NULL,
  NULL,
  USBD_CDC_GetHSCfgDesc,
  USBD_CDC_GetFSCfgDesc,
  USBD_CDC_GetOtherSpeedCfgDesc,
  USBD_CDC_GetDeviceQualifierDescriptor,
};

/* USB CDC device Configuration Descriptor */
__ALIGN_BEGIN uint8_t USBD_CDC_CfgHSDesc[USB_CDC_CONFIG_DESC_SIZ] __ALIGN_END =
{
  /*Configuration Descriptor*/
  0x09,   /* bLength: Configuration Descriptor size */
  USB_DESC_TYPE_CONFIGURATION,      /* bDescriptorType: Configuration */
  USB_CDC_CONFIG_DESC_SIZ,                /* wTotalLength:no of returned bytes */
  0x00,
  0x06,   /* bNumInterfaces: 6 interface */
  0x01,   /* bConfigurationValue: Configuration value */
  0x00,   /* iConfiguration: Index of string descriptor describing the configuration */
  0xC0,   /* bmAttributes: self powered */
  0x32,   /* MaxPower 0 mA */

  /*---------------------------------------------------------------------------*/

  /*Interface Descriptor */
  0x09,   /* bLength: Interface Descriptor size */
  USB_DESC_TYPE_INTERFACE,  /* bDescriptorType: Interface */
  /* Interface descriptor type */
  0x00,   /* bInterfaceNumber: Number of Interface */
  0x00,   /* bAlternateSetting: Alternate setting */
  0x01,   /* bNumEndpoints: One endpoints used */
  0x02,   /* bInterfaceClass: Communication Interface Class */
  0x02,   /* bInterfaceSubClass: Abstract Control Model */
  0x01,   /* bInterfaceProtocol: Common AT commands */
  0x00,   /* iInterface: */

  /*Header Functional Descriptor*/
  0x05,   /* bLength: Endpoint Descriptor size */
  0x24,   /* bDescriptorType: CS_INTERFACE */
  0x00,   /* bDescriptorSubtype: Header Func Desc */
  0x10,   /* bcdCDC: spec release number */
  0x01,

  /*Call Management Functional Descriptor*/
  0x05,   /* bFunctionLength */
  0x24,   /* bDescriptorType: CS_INTERFACE */
  0x01,   /* bDescriptorSubtype: Call Management Func Desc */
  0x00,   /* bmCapabilities: D0+D1 */
  0x01,   /* bDataInterface: 1 */

  /*ACM Functional Descriptor*/
  0x04,   /* bFunctionLength */
  0x24,   /* bDescriptorType: CS_INTERFACE */
  0x02,   /* bDescriptorSubtype: Abstract Control Management desc */
  0x02,   /* bmCapabilities */

  /*Union Functional Descriptor*/
  0x05,   /* bFunctionLength */
  0x24,   /* bDescriptorType: CS_INTERFACE */
  0x06,   /* bDescriptorSubtype: Union func desc */
  0x00,   /* bMasterInterface: Communication class interface */
  0x01,   /* bSlaveInterface0: Data Class Interface */

  /*Endpoint 2 Descriptor*/
  0x07,                           /* bLength: Endpoint Descriptor size */
  USB_DESC_TYPE_ENDPOINT,   /* bDescriptorType: Endpoint */
  CDC1_CMD_EP,                     /* bEndpointAddress */
  0x03,                           /* bmAttributes: Interrupt */
  LOBYTE(CDC_CMD_PACKET_SIZE),     /* wMaxPacketSize: */
  HIBYTE(CDC_CMD_PACKET_SIZE),
  CDC_HS_BINTERVAL,                           /* bInterval: */
  /*---------------------------------------------------------------------------*/

  /*Data class interface descriptor*/
  0x09,   /* bLength: Endpoint Descriptor size */
  USB_DESC_TYPE_INTERFACE,  /* bDescriptorType: */
  0x01,   /* bInterfaceNumber: Number of Interface */
  0x00,   /* bAlternateSetting: Alternate setting */
  0x02,   /* bNumEndpoints: Two endpoints used */
  0x0A,   /* bInterfaceClass: CDC */
  0x00,   /* bInterfaceSubClass: */
  0x00,   /* bInterfaceProtocol: */
  0x00,   /* iInterface: */

  /*Endpoint OUT Descriptor*/
  0x07,   /* bLength: Endpoint Descriptor size */
  USB_DESC_TYPE_ENDPOINT,      /* bDescriptorType: Endpoint */
  CDC1_OUT_EP,                        /* bEndpointAddress */
  0x02,                              /* bmAttributes: Bulk */
  LOBYTE(CDC_DATA_HS_MAX_PACKET_SIZE),  /* wMaxPacketSize: */
  HIBYTE(CDC_DATA_HS_MAX_PACKET_SIZE),
  0x00,                              /* bInterval: ignore for Bulk transfer */

  /*Endpoint IN Descriptor*/
  0x07,   /* bLength: Endpoint Descriptor size */
  USB_DESC_TYPE_ENDPOINT,      /* bDescriptorType: Endpoint */
  CDC1_IN_EP,                         /* bEndpointAddress */
  0x02,                              /* bmAttributes: Bulk */
  LOBYTE(CDC_DATA_HS_MAX_PACKET_SIZE),  /* wMaxPacketSize: */
  HIBYTE(CDC_DATA_HS_MAX_PACKET_SIZE),
  0x00                               /* bInterval: ignore for Bulk transfer */
} ;


/* USB CDC device Configuration Descriptor */
__ALIGN_BEGIN uint8_t USBD_CDC_CfgFSDesc[USB_CDC_CONFIG_DESC_SIZ] __ALIGN_END =
{

        //配置描述符
    /*Configuration Descriptor*/
    0x09,   /* bLength: Configuration Descriptor size */
    USB_DESC_TYPE_CONFIGURATION,      /* bDescriptorType: Configuration */
    0xCF,                /* wTotalLength LSB: 207 bytes (actual descriptor size) */
    0x00,                /* wTotalLength MSB */
    0x06,   /* bNumInterfaces: 2*3 interface *///这里是三个串口，所以修改为0x06
    0x01,   /* bConfigurationValue: Configuration value */
    0x00,   /* iConfiguration: Index of string descriptor describing the configuration */
    0xC0,   /* bmAttributes: self powered */
    0x32,   /* MaxPower 0 mA */

    /*---------------------------------------------------------------------------*/
    /*----------------------------------------CDC1--------------------------------*/
    //串口1的接口关联描述符

       /*IAD*/
    0x08,    /* bLength: Interface Association Descriptor size *///IAD长度
    0x0b,    /* bDescriptorType: Interface Association Descriptor*///IAD描述符编号固定值0x0b
    0x00,    /* bFirstlnterface: *///第一个接口号：0
    0x02,    /* bInterfaceCount: *///此IAD有几个接口：2
    0x02,    /* bFunctionClass: *///IAD代表设备类别：CDC-0x02
    0x02,    /* bFunctionSubClass: *///设备子类 0x02
    0x00,    /* bFunctionProtocol: *///协议 0x00
    0x00,    /* iFunction: */
    /*---------------------------------------------------------------------------*/

    //控制接口0描述符

    /*Interface Descriptor */
    0x09,   /* bLength: Interface Descriptor size */
    USB_DESC_TYPE_INTERFACE,  /* bDescriptorType: Interface */
    /* Interface descriptor type */
    0x00,   /* bInterfaceNumber: Number of Interface */
    0x00,   /* bAlternateSetting: Alternate setting */
    0x01,   /* bNumEndpoints: One endpoints used */
    0x02,   /* bInterfaceClass: Communication Interface Class */
    0x02,   /* bInterfaceSubClass: Abstract Control Model */
    0x01,   /* bInterfaceProtocol: Common AT commands */
    0x05,   /* iInterface: */

    /*Header Functional Descriptor*/
    0x05,   /* bLength: Endpoint Descriptor size */
    0x24,   /* bDescriptorType: CS_INTERFACE */
    0x00,   /* bDescriptorSubtype: Header Func Desc */
    0x10,   /* bcdCDC: spec release number */
    0x01,

    /*Call Management Functional Descriptor*/
    0x05,   /* bFunctionLength */
    0x24,   /* bDescriptorType: CS_INTERFACE */
    0x01,   /* bDescriptorSubtype: Call Management Func Desc */
    0x00,   /* bmCapabilities: D0+D1 */
    0x01,   /* bDataInterface: 1 */

    /*ACM Functional Descriptor*/
    0x04,   /* bFunctionLength */
    0x24,   /* bDescriptorType: CS_INTERFACE */
    0x02,   /* bDescriptorSubtype: Abstract Control Management desc */
    0x02,   /* bmCapabilities */

    /*Union Functional Descriptor*/
    0x05,   /* bFunctionLength */
    0x24,   /* bDescriptorType: CS_INTERFACE */
    0x06,   /* bDescriptorSubtype: Union func desc */
    0x00,   /* bMasterInterface: Communication class interface */
    0x01,   /* bSlaveInterface0: Data Class Interface */

    //控制接口0输入端点描述符

    /*Endpoint 2 Descriptor*/
    0x07,                           /* bLength: Endpoint Descriptor size */
    USB_DESC_TYPE_ENDPOINT,       /* bDescriptorType: Endpoint */
    CDC1_CMD_EP,                     /* bEndpointAddress *///修改为CDC1_CMD_EP
    0x03,                           /* bmAttributes: Interrupt */
    LOBYTE(CDC_CMD_PACKET_SIZE),     /* wMaxPacketSize: */
    HIBYTE(CDC_CMD_PACKET_SIZE),
    CDC_FS_BINTERVAL,                           /* bInterval: */
    /*---------------------------------------------------------------------------*/

    //数据接口1接口描述符

    /*Data class interface descriptor*/
    0x09,   /* bLength: Endpoint Descriptor size */
    USB_DESC_TYPE_INTERFACE,  /* bDescriptorType: */
    0x01,   /* bInterfaceNumber: Number of Interface */
    0x00,   /* bAlternateSetting: Alternate setting */
    0x02,   /* bNumEndpoints: Two endpoints used */
    0x0A,   /* bInterfaceClass: CDC */
    0x00,   /* bInterfaceSubClass: */
    0x00,   /* bInterfaceProtocol: */
    0x00,   /* iInterface: */

    //数据接口1输出端点描述符

    /*Endpoint OUT Descriptor*/
    0x07,   /* bLength: Endpoint Descriptor size */
    USB_DESC_TYPE_ENDPOINT,      /* bDescriptorType: Endpoint */
    CDC1_OUT_EP,                        /* bEndpointAddress *///修改为CDC1_OUT_EP
    0x02,                              /* bmAttributes: Bulk */
    LOBYTE(CDC_DATA_FS_MAX_PACKET_SIZE),  /* wMaxPacketSize: */
    HIBYTE(CDC_DATA_FS_MAX_PACKET_SIZE),
    0x00,                              /* bInterval: ignore for Bulk transfer */

    //数据接口1输入端点描述符

       /*Endpoint IN Descriptor*/
    0x07,   /* bLength: Endpoint Descriptor size */
    USB_DESC_TYPE_ENDPOINT,      /* bDescriptorType: Endpoint */
    CDC1_IN_EP,                         /* bEndpointAddress *///修改为CDC1_IN_EP
    0x02,                              /* bmAttributes: Bulk */
    LOBYTE(CDC_DATA_FS_MAX_PACKET_SIZE),  /* wMaxPacketSize: */
    HIBYTE(CDC_DATA_FS_MAX_PACKET_SIZE),
    0x00,                               /* bInterval: ignore for Bulk transfer */
    /*---------------------------------------------------------------------------*/
    /*----------------------------------------CDC2--------------------------------*/

    //串口2的接口关联描述符

 /*IAD*/
    0x08,    /* bLength: Interface Association Descriptor size *///IAD长度
    0x0b,    /* bDescriptorType: Interface Association Descriptor*///IAD描述符编号固定值0x0b
    0x02,    /* bFirstlnterface: *///第一个接口号：2
    0x02,    /* bInterfaceCount: *///此IAD有几个接口：2
    0x02,    /* bFunctionClass: *///IAD代表设备类别：CDC-0x02
    0x02,    /* bFunctionSubClass: *///设备子类 0x02
    0x00,    /* bFunctionProtocol: *///协议 0x00
    0x00,    /* iFunction: */
    /*---------------------------------------------------------------------------*/

    //控制接口2接口描述符

   /*Interface Descriptor */
    0x09,   /* bLength: Interface Descriptor size */
    USB_DESC_TYPE_INTERFACE,  /* bDescriptorType: Interface */
    /* Interface descriptor type */
    0x02,   /* bInterfaceNumber: Number of Interface *///修改为0x02
    0x00,   /* bAlternateSetting: Alternate setting */
    0x01,   /* bNumEndpoints: One endpoints used */
    0x02,   /* bInterfaceClass: Communication Interface Class */
    0x02,   /* bInterfaceSubClass: Abstract Control Model */
    0x01,   /* bInterfaceProtocol: Common AT commands */
    0x00,   /* iInterface: */

    /*Header Functional Descriptor*/
    0x05,   /* bLength: Endpoint Descriptor size */
    0x24,   /* bDescriptorType: CS_INTERFACE */
    0x00,   /* bDescriptorSubtype: Header Func Desc */
    0x10,   /* bcdCDC: spec release number */
    0x01,

    /*Call Management Functional Descriptor*/
    0x05,   /* bFunctionLength */
    0x24,   /* bDescriptorType: CS_INTERFACE */
    0x01,   /* bDescriptorSubtype: Call Management Func Desc */
    0x00,   /* bmCapabilities: D0+D1 */
    0x03,   /* bDataInterface: 1 */

    /*ACM Functional Descriptor*/
    0x04,   /* bFunctionLength */
    0x24,   /* bDescriptorType: CS_INTERFACE */
    0x02,   /* bDescriptorSubtype: Abstract Control Management desc */
    0x02,   /* bmCapabilities */

    /*Union Functional Descriptor*/
    0x05,   /* bFunctionLength */
    0x24,   /* bDescriptorType: CS_INTERFACE */
    0x06,   /* bDescriptorSubtype: Union func desc */
    0x02,   /* bMasterInterface: Communication class interface */
    0x03,   /* bSlaveInterface0: Data Class Interface */

    //控制接口2输入端点描述符

    /*Endpoint 2 Descriptor*/
    0x07,                           /* bLength: Endpoint Descriptor size */
    USB_DESC_TYPE_ENDPOINT,   /* bDescriptorType: Endpoint */
    CDC2_CMD_EP,                     /* bEndpointAddress *///修改为CDC2_CMD_EP
    0x03,                           /* bmAttributes: Interrupt */
    LOBYTE(CDC_CMD_PACKET_SIZE),     /* wMaxPacketSize: */
    HIBYTE(CDC_CMD_PACKET_SIZE),
    CDC_FS_BINTERVAL,                           /* bInterval: */
    /*---------------------------------------------------------------------------*/

    //数据接口3接口描述符

    /*Data class interface descriptor*/
    0x09,   /* bLength: Endpoint Descriptor size */
    USB_DESC_TYPE_INTERFACE,  /* bDescriptorType: */
    0x03,   /* bInterfaceNumber: Number of Interface *///修改为0x03
    0x00,   /* bAlternateSetting: Alternate setting */
    0x02,   /* bNumEndpoints: Two endpoints used */
    0x0A,   /* bInterfaceClass: CDC */
    0x00,   /* bInterfaceSubClass: */
    0x00,   /* bInterfaceProtocol: */
    0x00,   /* iInterface: */

    //数据接口3输出端点描述符

    /*Endpoint OUT Descriptor*/
    0x07,   /* bLength: Endpoint Descriptor size */
    USB_DESC_TYPE_ENDPOINT,      /* bDescriptorType: Endpoint */
    CDC2_OUT_EP,                        /* bEndpointAddress *///修改为CDC2_OUT_EP
    0x02,                              /* bmAttributes: Bulk */
    LOBYTE(CDC_DATA_FS_MAX_PACKET_SIZE),  /* wMaxPacketSize: */
    HIBYTE(CDC_DATA_FS_MAX_PACKET_SIZE),
    0x00,                              /* bInterval: ignore for Bulk transfer */

    //数据接口3输入端点描述符

    /*Endpoint IN Descriptor*/
    0x07,   /* bLength: Endpoint Descriptor size */
    USB_DESC_TYPE_ENDPOINT,      /* bDescriptorType: Endpoint */
    CDC2_IN_EP,                         /* bEndpointAddress *///修改为CDC2_IN_EP
    0x02,                              /* bmAttributes: Bulk */
    LOBYTE(CDC_DATA_FS_MAX_PACKET_SIZE),  /* wMaxPacketSize: */
    HIBYTE(CDC_DATA_FS_MAX_PACKET_SIZE),
    0x00,                               /* bInterval: ignore for Bulk transfer */

    //串口3的接口关联描述符

 /*IAD*/
    0x08,    /* bLength: Interface Association Descriptor size *///IAD长度
    0x0b,    /* bDescriptorType: Interface Association Descriptor*///IAD描述符编号固定值0x0b
    0x04,    /* bFirstlnterface: *///第一个接口号：4
    0x02,    /* bInterfaceCount: *///此IAD有几个接口：2
    0x02,    /* bFunctionClass: *///IAD代表设备类别：CDC-0x02
    0x02,    /* bFunctionSubClass: *///设备子类 0x02
    0x00,    /* bFunctionProtocol: *///协议 0x00
    0x00,    /* iFunction: */
    /*---------------------------------------------------------------------------*/

    //控制接口4接口描述符

   /*Interface Descriptor */
    0x09,   /* bLength: Interface Descriptor size */
    USB_DESC_TYPE_INTERFACE,  /* bDescriptorType: Interface */
    /* Interface descriptor type */
    0x04,   /* bInterfaceNumber: Number of Interface *///控制接口4
    0x00,   /* bAlternateSetting: Alternate setting */
    0x01,   /* bNumEndpoints: One endpoints used */
    0x02,   /* bInterfaceClass: Communication Interface Class */
    0x02,   /* bInterfaceSubClass: Abstract Control Model */
    0x01,   /* bInterfaceProtocol: Common AT commands */
    0x00,   /* iInterface: */

    /*Header Functional Descriptor*/
    0x05,   /* bLength: Endpoint Descriptor size */
    0x24,   /* bDescriptorType: CS_INTERFACE */
    0x00,   /* bDescriptorSubtype: Header Func Desc */
    0x10,   /* bcdCDC: spec release number */
    0x01,

    /*Call Management Functional Descriptor*/
    0x05,   /* bFunctionLength */
    0x24,   /* bDescriptorType: CS_INTERFACE */
    0x01,   /* bDescriptorSubtype: Call Management Func Desc */
    0x00,   /* bmCapabilities: D0+D1 */
    0x05,   /* bDataInterface: 1 */

    /*ACM Functional Descriptor*/
    0x04,   /* bFunctionLength */
    0x24,   /* bDescriptorType: CS_INTERFACE */
    0x02,   /* bDescriptorSubtype: Abstract Control Management desc */
    0x02,   /* bmCapabilities */

    /*Union Functional Descriptor*/
    0x05,   /* bFunctionLength */
    0x24,   /* bDescriptorType: CS_INTERFACE */
    0x06,   /* bDescriptorSubtype: Union func desc */
    0x04,   /* bMasterInterface: Communication class interface (控制接口4)*/
    0x05,   /* bSlaveInterface0: Data Class Interface (数据接口5)*/

    //控制接口4输入端点描述符

    /*Endpoint 2 Descriptor*/
    0x07,                           /* bLength: Endpoint Descriptor size */
    USB_DESC_TYPE_ENDPOINT,   /* bDescriptorType: Endpoint */
    CDC3_CMD_EP,                     /* bEndpointAddress *///修改为CDC3_CMD_EP
    0x03,                           /* bmAttributes: Interrupt */
    LOBYTE(CDC_CMD_PACKET_SIZE),     /* wMaxPacketSize: */
    HIBYTE(CDC_CMD_PACKET_SIZE),
    CDC_FS_BINTERVAL,                           /* bInterval: */
    /*---------------------------------------------------------------------------*/

    //数据接口5接口描述符

    /*Data class interface descriptor*/
    0x09,   /* bLength: Endpoint Descriptor size */
    USB_DESC_TYPE_INTERFACE,  /* bDescriptorType: */
    0x05,   /* bInterfaceNumber: Number of Interface *///(数据接口5)
    0x00,   /* bAlternateSetting: Alternate setting */
    0x02,   /* bNumEndpoints: Two endpoints used */
    0x0A,   /* bInterfaceClass: CDC */
    0x00,   /* bInterfaceSubClass: */
    0x00,   /* bInterfaceProtocol: */
    0x00,   /* iInterface: */

    //数据接口5输出端点描述符

    /*Endpoint OUT Descriptor*/
    0x07,   /* bLength: Endpoint Descriptor size */
    USB_DESC_TYPE_ENDPOINT,      /* bDescriptorType: Endpoint */
    CDC3_OUT_EP,                        /* bEndpointAddress *///修改为CDC2_OUT_EP
    0x02,                              /* bmAttributes: Bulk */
    LOBYTE(CDC_DATA_FS_MAX_PACKET_SIZE),  /* wMaxPacketSize: */
    HIBYTE(CDC_DATA_FS_MAX_PACKET_SIZE),
    0x00,                              /* bInterval: ignore for Bulk transfer */

    //数据接口5输入端点描述符

    /*Endpoint IN Descriptor*/
    0x07,   /* bLength: Endpoint Descriptor size */
    USB_DESC_TYPE_ENDPOINT,      /* bDescriptorType: Endpoint */
    CDC3_IN_EP,                         /* bEndpointAddress *///修改为CDC2_IN_EP
    0x02,                              /* bmAttributes: Bulk */
    LOBYTE(CDC_DATA_FS_MAX_PACKET_SIZE),  /* wMaxPacketSize: */
    HIBYTE(CDC_DATA_FS_MAX_PACKET_SIZE),
    0x00,                               /* bInterval: ignore for Bulk transfer */
} ;

__ALIGN_BEGIN uint8_t USBD_CDC_OtherSpeedCfgDesc[USB_CDC_CONFIG_DESC_SIZ] __ALIGN_END =
{
  0x09,   /* bLength: Configuation Descriptor size */
  USB_DESC_TYPE_OTHER_SPEED_CONFIGURATION,
  USB_CDC_CONFIG_DESC_SIZ,
  0x00,
  0x02,   /* bNumInterfaces: 2 interfaces */
  0x01,   /* bConfigurationValue: */
  0x04,   /* iConfiguration: */
  0xC0,   /* bmAttributes: */
  0x32,   /* MaxPower 100 mA */

  /*Interface Descriptor */
  0x09,   /* bLength: Interface Descriptor size */
  USB_DESC_TYPE_INTERFACE,  /* bDescriptorType: Interface */
  /* Interface descriptor type */
  0x00,   /* bInterfaceNumber: Number of Interface */
  0x00,   /* bAlternateSetting: Alternate setting */
  0x01,   /* bNumEndpoints: One endpoints used */
  0x02,   /* bInterfaceClass: Communication Interface Class */
  0x02,   /* bInterfaceSubClass: Abstract Control Model */
  0x01,   /* bInterfaceProtocol: Common AT commands */
  0x00,   /* iInterface: */

  /*Header Functional Descriptor*/
  0x05,   /* bLength: Endpoint Descriptor size */
  0x24,   /* bDescriptorType: CS_INTERFACE */
  0x00,   /* bDescriptorSubtype: Header Func Desc */
  0x10,   /* bcdCDC: spec release number */
  0x01,

  /*Call Management Functional Descriptor*/
  0x05,   /* bFunctionLength */
  0x24,   /* bDescriptorType: CS_INTERFACE */
  0x01,   /* bDescriptorSubtype: Call Management Func Desc */
  0x00,   /* bmCapabilities: D0+D1 */
  0x01,   /* bDataInterface: 1 */

  /*ACM Functional Descriptor*/
  0x04,   /* bFunctionLength */
  0x24,   /* bDescriptorType: CS_INTERFACE */
  0x02,   /* bDescriptorSubtype: Abstract Control Management desc */
  0x02,   /* bmCapabilities */

  /*Union Functional Descriptor*/
  0x05,   /* bFunctionLength */
  0x24,   /* bDescriptorType: CS_INTERFACE */
  0x06,   /* bDescriptorSubtype: Union func desc */
  0x00,   /* bMasterInterface: Communication class interface */
  0x01,   /* bSlaveInterface0: Data Class Interface */

  /*Endpoint 2 Descriptor*/
  0x07,                           /* bLength: Endpoint Descriptor size */
  USB_DESC_TYPE_ENDPOINT,         /* bDescriptorType: Endpoint */
  CDC1_CMD_EP,                     /* bEndpointAddress */
  0x03,                           /* bmAttributes: Interrupt */
  LOBYTE(CDC_CMD_PACKET_SIZE),     /* wMaxPacketSize: */
  HIBYTE(CDC_CMD_PACKET_SIZE),
  CDC_FS_BINTERVAL,                           /* bInterval: */

  /*---------------------------------------------------------------------------*/

  /*Data class interface descriptor*/
  0x09,   /* bLength: Endpoint Descriptor size */
  USB_DESC_TYPE_INTERFACE,  /* bDescriptorType: */
  0x01,   /* bInterfaceNumber: Number of Interface */
  0x00,   /* bAlternateSetting: Alternate setting */
  0x02,   /* bNumEndpoints: Two endpoints used */
  0x0A,   /* bInterfaceClass: CDC */
  0x00,   /* bInterfaceSubClass: */
  0x00,   /* bInterfaceProtocol: */
  0x00,   /* iInterface: */

  /*Endpoint OUT Descriptor*/
  0x07,   /* bLength: Endpoint Descriptor size */
  USB_DESC_TYPE_ENDPOINT,      /* bDescriptorType: Endpoint */
  CDC1_OUT_EP,                        /* bEndpointAddress */
  0x02,                              /* bmAttributes: Bulk */
  0x40,                              /* wMaxPacketSize: */
  0x00,
  0x00,                              /* bInterval: ignore for Bulk transfer */

  /*Endpoint IN Descriptor*/
  0x07,   /* bLength: Endpoint Descriptor size */
  USB_DESC_TYPE_ENDPOINT,     /* bDescriptorType: Endpoint */
  CDC1_IN_EP,                        /* bEndpointAddress */
  0x02,                             /* bmAttributes: Bulk */
  0x40,                             /* wMaxPacketSize: */
  0x00,
  0x00                              /* bInterval */
};

/**
  * @}
  */

/** @defgroup USBD_CDC_Private_Functions
  * @{
  */

/**
  * @brief  USBD_CDC_Init
  *         Initialize the CDC interface
  * @param  pdev: device instance
  * @param  cfgidx: Configuration index
  * @retval status
  */
static uint8_t  USBD_CDC_Init(USBD_HandleTypeDef *pdev, uint8_t cfgidx)
{
  uint8_t ret = 0U;
  USBD_CDC_HandleTypeDef   *hcdc;

  if (pdev->dev_speed == USBD_SPEED_HIGH)
  {
    /* Open EP1 IN */
    USBD_LL_OpenEP(pdev, CDC1_IN_EP, USBD_EP_TYPE_BULK,
                   CDC_DATA_HS_IN_PACKET_SIZE);

    pdev->ep_in[CDC1_IN_EP & 0xFU].is_used = 1U;

    /* Open EP1 OUT */
    USBD_LL_OpenEP(pdev, CDC1_OUT_EP, USBD_EP_TYPE_BULK,
                   CDC_DATA_HS_OUT_PACKET_SIZE);

    pdev->ep_out[CDC1_OUT_EP & 0xFU].is_used = 1U;
      
    /* Open EP2 IN */
    USBD_LL_OpenEP(pdev, CDC2_IN_EP, USBD_EP_TYPE_BULK,
                   CDC_DATA_HS_IN_PACKET_SIZE);

    pdev->ep_in[CDC2_IN_EP & 0xFU].is_used = 1U;

    /* Open EP2 OUT */
    USBD_LL_OpenEP(pdev, CDC2_OUT_EP, USBD_EP_TYPE_BULK,
                   CDC_DATA_HS_OUT_PACKET_SIZE);

    pdev->ep_out[CDC2_OUT_EP & 0xFU].is_used = 1U;

    /* Open EP3 IN */
    USBD_LL_OpenEP(pdev, CDC3_IN_EP, USBD_EP_TYPE_BULK, CDC_DATA_HS_IN_PACKET_SIZE);
    pdev->ep_in[CDC3_IN_EP & 0xFU].is_used = 1U;
    /* Open EP3 OUT */
    USBD_LL_OpenEP(pdev, CDC3_OUT_EP, USBD_EP_TYPE_BULK, CDC_DATA_HS_OUT_PACKET_SIZE);
    pdev->ep_out[CDC3_OUT_EP & 0xFU].is_used = 1U;

  }
  else
  {
    /* Open EP1 IN */
    USBD_LL_OpenEP(pdev, CDC1_IN_EP, USBD_EP_TYPE_BULK,
                   CDC_DATA_FS_IN_PACKET_SIZE);

    pdev->ep_in[CDC1_IN_EP & 0xFU].is_used = 1U;

    /* Open EP1 OUT */
    USBD_LL_OpenEP(pdev, CDC1_OUT_EP, USBD_EP_TYPE_BULK,
                   CDC_DATA_FS_OUT_PACKET_SIZE);

    pdev->ep_out[CDC1_OUT_EP & 0xFU].is_used = 1U;
      
    /* Open EP2 IN */
    USBD_LL_OpenEP(pdev, CDC2_IN_EP, USBD_EP_TYPE_BULK,
                   CDC_DATA_FS_IN_PACKET_SIZE);

    pdev->ep_in[CDC2_IN_EP & 0xFU].is_used = 1U;

    /* Open EP2 OUT */
    USBD_LL_OpenEP(pdev, CDC2_OUT_EP, USBD_EP_TYPE_BULK,
                   CDC_DATA_FS_OUT_PACKET_SIZE);

    pdev->ep_out[CDC2_OUT_EP & 0xFU].is_used = 1U;

    USBD_LL_OpenEP(pdev, CDC3_IN_EP, USBD_EP_TYPE_BULK, CDC_DATA_FS_IN_PACKET_SIZE);
    pdev->ep_in[CDC3_IN_EP & 0xFU].is_used = 1U;
    USBD_LL_OpenEP(pdev, CDC3_OUT_EP, USBD_EP_TYPE_BULK, CDC_DATA_FS_OUT_PACKET_SIZE);
    pdev->ep_out[CDC3_OUT_EP & 0xFU].is_used = 1U;
  }
  /* Open Command IN EP1 */
  USBD_LL_OpenEP(pdev, CDC1_CMD_EP, USBD_EP_TYPE_INTR, CDC_CMD_PACKET_SIZE);
  pdev->ep_in[CDC1_CMD_EP & 0xFU].is_used = 1U;
  /* Open Command IN EP2 */
  USBD_LL_OpenEP(pdev, CDC2_CMD_EP, USBD_EP_TYPE_INTR, CDC_CMD_PACKET_SIZE);
  pdev->ep_in[CDC2_CMD_EP & 0xFU].is_used = 1U;

  USBD_LL_OpenEP(pdev, CDC3_CMD_EP, USBD_EP_TYPE_INTR, CDC_CMD_PACKET_SIZE);
  pdev->ep_in[CDC3_CMD_EP & 0xFU].is_used = 1U;
  
  pdev->pClassData = USBD_malloc(sizeof(USBD_CDC_HandleTypeDef));

  if (pdev->pClassData == NULL)
  {
    ret = 1U;
  }
  else
  {
    hcdc = (USBD_CDC_HandleTypeDef *) pdev->pClassData;
    /* Init command opcodes to "no pending command" */
    hcdc->CmdOpCode1 = 0xFFU;
    hcdc->CmdOpCode2 = 0xFFU;
    hcdc->CmdOpCode3 = 0xFFU;

    /* Init  physical Interface components */
    ((USBD_CDC_ItfTypeDef *)pdev->pUserData)->Init();

    /* Init Xfer states */
    hcdc->TxState1 = 0U;
    hcdc->RxState1 = 0U;
    hcdc->TxState2 = 0U;
    hcdc->RxState2 = 0U;
    hcdc->TxState3 = 0U;
    hcdc->RxState3 = 0U;

    if (pdev->dev_speed == USBD_SPEED_HIGH)
    {
      /* Prepare Out endpoint to receive next packet */
      USBD_LL_PrepareReceive(pdev, CDC1_OUT_EP, hcdc->RxBuffer1,
                             CDC_DATA_HS_OUT_PACKET_SIZE);
      /* Prepare Out endpoint to receive next packet */
      USBD_LL_PrepareReceive(pdev, CDC2_OUT_EP, hcdc->RxBuffer2,
                             CDC_DATA_HS_OUT_PACKET_SIZE);
      /* Prepare Out endpoint to receive next packet */
      USBD_LL_PrepareReceive(pdev, CDC3_OUT_EP, hcdc->RxBuffer3,
                             CDC_DATA_HS_OUT_PACKET_SIZE);
    }
    else
    {
      /* Prepare Out endpoint to receive next packet */
      USBD_LL_PrepareReceive(pdev, CDC1_OUT_EP, hcdc->RxBuffer1,
                             CDC_DATA_FS_OUT_PACKET_SIZE);
      /* Prepare Out endpoint to receive next packet */
      USBD_LL_PrepareReceive(pdev, CDC2_OUT_EP, hcdc->RxBuffer2,
                             CDC_DATA_FS_OUT_PACKET_SIZE);
      /* Prepare Out endpoint to receive next packet */
      USBD_LL_PrepareReceive(pdev, CDC3_OUT_EP, hcdc->RxBuffer3, CDC_DATA_FS_OUT_PACKET_SIZE);
    }
  }
  return ret;
}

/**
  * @brief  USBD_CDC_Init
  *         DeInitialize the CDC layer
  * @param  pdev: device instance
  * @param  cfgidx: Configuration index
  * @retval status
  */
static uint8_t  USBD_CDC_DeInit(USBD_HandleTypeDef *pdev, uint8_t cfgidx)
{
  uint8_t ret = 0U;

  /* Close EP IN */
  USBD_LL_CloseEP(pdev, CDC1_IN_EP);
  pdev->ep_in[CDC1_IN_EP & 0xFU].is_used = 0U;

  /* Close EP OUT */
  USBD_LL_CloseEP(pdev, CDC1_OUT_EP);
  pdev->ep_out[CDC1_OUT_EP & 0xFU].is_used = 0U;

  /* Close Command IN EP */
  USBD_LL_CloseEP(pdev, CDC1_CMD_EP);
  pdev->ep_in[CDC1_CMD_EP & 0xFU].is_used = 0U;

  /* Close EP IN */
  USBD_LL_CloseEP(pdev, CDC2_IN_EP);
  pdev->ep_in[CDC2_IN_EP & 0xFU].is_used = 0U;

  /* Close EP OUT */
  USBD_LL_CloseEP(pdev, CDC2_OUT_EP);
  pdev->ep_out[CDC2_OUT_EP & 0xFU].is_used = 0U;

  /* Close Command IN EP */
  USBD_LL_CloseEP(pdev, CDC2_CMD_EP);
  pdev->ep_in[CDC2_CMD_EP & 0xFU].is_used = 0U;

  /* Close EP IN */
  USBD_LL_CloseEP(pdev, CDC3_IN_EP);
  pdev->ep_in[CDC3_IN_EP & 0xFU].is_used = 0U;

  /* Close EP OUT */
  USBD_LL_CloseEP(pdev, CDC3_OUT_EP);
  pdev->ep_out[CDC3_OUT_EP & 0xFU].is_used = 0U;

  /* Close Command IN EP */
  USBD_LL_CloseEP(pdev, CDC3_CMD_EP);
  pdev->ep_in[CDC3_CMD_EP & 0xFU].is_used = 0U;
  /* DeInit  physical Interface components */
  if (pdev->pClassData != NULL)
  {
    ((USBD_CDC_ItfTypeDef *)pdev->pUserData)->DeInit();
    USBD_free(pdev->pClassData);
    pdev->pClassData = NULL;
  }

  return ret;
}

/**
  * @brief  USBD_CDC_Setup
  *         Handle the CDC specific requests
  * @param  pdev: instance
  * @param  req: usb requests
  * @retval status
  */
static uint8_t USBD_CDC_Setup(USBD_HandleTypeDef *pdev,
                               USBD_SetupReqTypedef *req)
{
  USBD_CDC_HandleTypeDef *hcdc = (USBD_CDC_HandleTypeDef *)pdev->pClassData;
  uint8_t ifalt = 0U;
  uint16_t status_info = 0U;
  uint8_t ret = USBD_OK;
  uint8_t cdc_idx = 0xFF; // 默认无效值
  
  // 根据接口号确定CDC索引
  // CDC1: 接口0和1, CDC2: 接口2和3, CDC3: 接口4和5
  if (req->wIndex <= 1) {
    cdc_idx = 0; // CDC1
  } else if (req->wIndex <= 3) {
    cdc_idx = 1; // CDC2  
  } else if (req->wIndex <= 5) {
    cdc_idx = 2; // CDC3
  }

  switch (req->bmRequest & USB_REQ_TYPE_MASK)
  {
    case USB_REQ_TYPE_CLASS:
      if (req->wLength)
      {
        if (req->bmRequest & 0x80U)
        {
          // 主机请求数据（IN）
          ((USBD_CDC_ItfTypeDef *)pdev->pUserData)->Control(cdc_idx, req->bRequest,
                                                            (uint8_t *)(void *)hcdc->data,
                                                            req->wLength);
          USBD_CtlSendData(pdev, (uint8_t *)(void *)hcdc->data, req->wLength);
        }
        else
        {
          // 主机发送数据（OUT）
          // 根据CDC索引存储命令信息
          if (cdc_idx == 0) {
            hcdc->CmdOpCode1 = req->bRequest;
            hcdc->CmdLength1 = (uint8_t)req->wLength;
          } else if (cdc_idx == 1) {
            hcdc->CmdOpCode2 = req->bRequest;
            hcdc->CmdLength2 = (uint8_t)req->wLength;
          } else if (cdc_idx == 2) {
            hcdc->CmdOpCode3 = req->bRequest;
            hcdc->CmdLength3 = (uint8_t)req->wLength;
          }
          
          USBD_CtlPrepareRx(pdev, (uint8_t *)(void *)hcdc->data, req->wLength);
        }
      }
      else
      {
        ((USBD_CDC_ItfTypeDef *)pdev->pUserData)->Control(cdc_idx, req->bRequest,
                                                          (uint8_t *)(void *)req, 0U);
      }
      break;

    case USB_REQ_TYPE_STANDARD:
      // 标准请求处理保持不变
      switch (req->bRequest)
      {
        case USB_REQ_GET_STATUS:
          if (pdev->dev_state == USBD_STATE_CONFIGURED)
          {
            USBD_CtlSendData(pdev, (uint8_t *)(void *)&status_info, 2U);
          }
          else
          {
            USBD_CtlError(pdev, req);
            ret = USBD_FAIL;
          }
          break;

        case USB_REQ_GET_INTERFACE:
          if (pdev->dev_state == USBD_STATE_CONFIGURED)
          {
            USBD_CtlSendData(pdev, &ifalt, 1U);
          }
          else
          {
            USBD_CtlError(pdev, req);
            ret = USBD_FAIL;
          }
          break;

        case USB_REQ_SET_INTERFACE:
          if (pdev->dev_state != USBD_STATE_CONFIGURED)
          {
            USBD_CtlError(pdev, req);
            ret = USBD_FAIL;
          }
          break;

        default:
          USBD_CtlError(pdev, req);
          ret = USBD_FAIL;
          break;
      }
      break;

    default:
      USBD_CtlError(pdev, req);
      ret = USBD_FAIL;
      break;
  }

  return ret;
}

/**
  * @brief  USBD_CDC_DataIn
  *         Data sent on non-control IN endpoint
  * @param  pdev: device instance
  * @param  epnum: endpoint number
  * @retval status
  */
static uint8_t  USBD_CDC_DataIn(USBD_HandleTypeDef *pdev, uint8_t epnum)
{
  USBD_CDC_HandleTypeDef *hcdc = (USBD_CDC_HandleTypeDef *)pdev->pClassData;
  PCD_HandleTypeDef *hpcd = pdev->pData;

  if (pdev->pClassData != NULL)
  {
    /* 根据端点号判断是哪个CDC */
    switch(epnum)
    {
      case (CDC1_IN_EP & 0x0FU):
        if ((pdev->ep_in[epnum].total_length > 0U) && 
            ((pdev->ep_in[epnum].total_length % hpcd->IN_ep[epnum].maxpacket) == 0U))
        {
          pdev->ep_in[epnum].total_length = 0U;
          /* Send ZLP on the correct IN endpoint address (not the ep index) */
          USBD_LL_Transmit(pdev, CDC1_IN_EP, NULL, 0U);
        }
        else
        {
          hcdc->TxState1 = 0U;
          // 发送完成，检查是否有待发送的数据
          extern void CDC_TxComplete_Callback(uint8_t cdc_idx);
          CDC_TxComplete_Callback(0);
        }
        break;
        
      case (CDC2_IN_EP & 0x0FU):
        if ((pdev->ep_in[epnum].total_length > 0U) && 
            ((pdev->ep_in[epnum].total_length % hpcd->IN_ep[epnum].maxpacket) == 0U))
        {
          pdev->ep_in[epnum].total_length = 0U;
          /* Send ZLP on the correct IN endpoint address (not the ep index) */
          USBD_LL_Transmit(pdev, CDC2_IN_EP, NULL, 0U);
        }
        else
        {
          hcdc->TxState2 = 0U;
          // 发送完成，检查是否有待发送的数据
          extern void CDC_TxComplete_Callback(uint8_t cdc_idx);
          CDC_TxComplete_Callback(1);
        }
        break;
        
      case (CDC3_IN_EP & 0x0FU):  // 新增
        if ((pdev->ep_in[epnum].total_length > 0U) && 
            ((pdev->ep_in[epnum].total_length % hpcd->IN_ep[epnum].maxpacket) == 0U))
        {
          pdev->ep_in[epnum].total_length = 0U;
          /* Send ZLP on the correct IN endpoint address (not the ep index) */
          USBD_LL_Transmit(pdev, CDC3_IN_EP, NULL, 0U);
        }
        else
        {
          hcdc->TxState3 = 0U;
          // 发送完成，检查是否有待发送的数据
          extern void CDC_TxComplete_Callback(uint8_t cdc_idx);
          CDC_TxComplete_Callback(2);
        }
        break;
    }
    return USBD_OK;
  }
  else
  {
    return USBD_FAIL;
  }
}

/**
  * @brief  USBD_CDC_DataOut
  *         Data received on non-control Out endpoint
  * @param  pdev: device instance
  * @param  epnum: endpoint number
  * @retval status
  */
static uint8_t  USBD_CDC_DataOut(USBD_HandleTypeDef *pdev, uint8_t epnum)
{
  USBD_CDC_HandleTypeDef *hcdc = (USBD_CDC_HandleTypeDef *)pdev->pClassData;
  
  if (pdev->pClassData != NULL)
  {
    /* 根据端点号判断是哪个CDC */
    switch(epnum)
    {
      case (CDC1_OUT_EP & 0x0FU):
        hcdc->RxLength1 = USBD_LL_GetRxDataSize(pdev, epnum);
        if (hcdc->RxBuffer1 != NULL && hcdc->RxLength1 > 0)
        {
          ((USBD_CDC_ItfTypeDef *)pdev->pUserData)->Receive(0, hcdc->RxBuffer1, &hcdc->RxLength1);
        }
        break;
        
      case (CDC2_OUT_EP & 0x0FU):
        hcdc->RxLength2 = USBD_LL_GetRxDataSize(pdev, epnum);
        if (hcdc->RxBuffer2 != NULL && hcdc->RxLength2 > 0)
        {
          ((USBD_CDC_ItfTypeDef *)pdev->pUserData)->Receive(1, hcdc->RxBuffer2, &hcdc->RxLength2);
        }
        break;
        
      case (CDC3_OUT_EP & 0x0FU):  // 新增
        hcdc->RxLength3 = USBD_LL_GetRxDataSize(pdev, epnum);
        if (hcdc->RxBuffer3 != NULL && hcdc->RxLength3 > 0)
        {
          ((USBD_CDC_ItfTypeDef *)pdev->pUserData)->Receive(2, hcdc->RxBuffer3, &hcdc->RxLength3);
        }
        break;
    }
    return USBD_OK;
  }
  else
  {
    return USBD_FAIL;
  }
}

/**
  * @brief  USBD_CDC_EP0_RxReady
  *         Handle EP0 Rx Ready event
  * @param  pdev: device instance
  * @retval status
  */
static uint8_t USBD_CDC_EP0_RxReady(USBD_HandleTypeDef *pdev)
{
  USBD_CDC_HandleTypeDef *hcdc = (USBD_CDC_HandleTypeDef *)pdev->pClassData;
  uint8_t cdc_idx = 0xFF;
  
  if (pdev->pUserData != NULL)
  {
    // 检查哪个CDC有未处理的命令
    if (hcdc->CmdOpCode1 != 0xFFU)
    {
      cdc_idx = 0;
      if (hcdc->CmdOpCode1 == CDC_SET_LINE_CODING)
      {
          // 处理线路编码设置
          extern void CDC_ProcessLineCoding(uint8_t cdc_idx, uint8_t *line_coding);
          CDC_ProcessLineCoding(cdc_idx, (uint8_t *)hcdc->data);
      }
      ((USBD_CDC_ItfTypeDef *)pdev->pUserData)->Control(cdc_idx,
                                                        hcdc->CmdOpCode1,
                                                        (uint8_t *)(void *)hcdc->data,
                                                        (uint16_t)hcdc->CmdLength1);
      hcdc->CmdOpCode1 = 0xFFU;
    }
    else if (hcdc->CmdOpCode2 != 0xFFU)
    {
      cdc_idx = 1;
      if (hcdc->CmdOpCode2 == CDC_SET_LINE_CODING)
      {
          // 处理线路编码设置
          extern void CDC_ProcessLineCoding(uint8_t cdc_idx, uint8_t *line_coding);
          CDC_ProcessLineCoding(cdc_idx, (uint8_t *)hcdc->data);
      }
      ((USBD_CDC_ItfTypeDef *)pdev->pUserData)->Control(cdc_idx,
                                                        hcdc->CmdOpCode2,
                                                        (uint8_t *)(void *)hcdc->data,
                                                        (uint16_t)hcdc->CmdLength2);
      hcdc->CmdOpCode2 = 0xFFU;
    }
    else if (hcdc->CmdOpCode3 != 0xFFU)
    {
      cdc_idx = 2;
      if (hcdc->CmdOpCode3 == CDC_SET_LINE_CODING)
      {
          // 处理线路编码设置
          extern void CDC_ProcessLineCoding(uint8_t cdc_idx, uint8_t *line_coding);
          CDC_ProcessLineCoding(cdc_idx, (uint8_t *)hcdc->data);
      }
      ((USBD_CDC_ItfTypeDef *)pdev->pUserData)->Control(cdc_idx,
                                                        hcdc->CmdOpCode3,
                                                        (uint8_t *)(void *)hcdc->data,
                                                        (uint16_t)hcdc->CmdLength3);
      hcdc->CmdOpCode3 = 0xFFU;
    }
  }
  return USBD_OK;
}

/**
  * @brief  USBD_CDC_GetFSCfgDesc
  *         Return configuration descriptor
  * @param  speed : current device speed
  * @param  length : pointer data length
  * @retval pointer to descriptor buffer
  */
static uint8_t  *USBD_CDC_GetFSCfgDesc(uint16_t *length)
{
  /* 从描述符的第 2-3 字节读取实际的 wTotalLength */
  *length = (uint16_t)((USBD_CDC_CfgFSDesc[3] << 8) | USBD_CDC_CfgFSDesc[2]);
  return USBD_CDC_CfgFSDesc;
}

/**
  * @brief  USBD_CDC_GetHSCfgDesc
  *         Return configuration descriptor
  * @param  speed : current device speed
  * @param  length : pointer data length
  * @retval pointer to descriptor buffer
  */
static uint8_t  *USBD_CDC_GetHSCfgDesc(uint16_t *length)
{
  /* 从描述符的第 2-3 字节读取实际的 wTotalLength */
  *length = (uint16_t)((USBD_CDC_CfgFSDesc[3] << 8) | USBD_CDC_CfgFSDesc[2]);
  return USBD_CDC_CfgFSDesc;
}

/**
  * @brief  USBD_CDC_GetCfgDesc
  *         Return configuration descriptor
  * @param  speed : current device speed
  * @param  length : pointer data length
  * @retval pointer to descriptor buffer
  */
static uint8_t  *USBD_CDC_GetOtherSpeedCfgDesc(uint16_t *length)
{
  /* 从描述符的第 2-3 字节读取实际的 wTotalLength */
  *length = (uint16_t)((USBD_CDC_CfgFSDesc[3] << 8) | USBD_CDC_CfgFSDesc[2]);
  return USBD_CDC_CfgFSDesc;
}

/**
* @brief  DeviceQualifierDescriptor
*         return Device Qualifier descriptor
* @param  length : pointer data length
* @retval pointer to descriptor buffer
*/
uint8_t  *USBD_CDC_GetDeviceQualifierDescriptor(uint16_t *length)
{
  *length = sizeof(USBD_CDC_DeviceQualifierDesc);
  return USBD_CDC_DeviceQualifierDesc;
}

/**
* @brief  USBD_CDC_RegisterInterface
  * @param  pdev: device instance
  * @param  fops: CD  Interface callback
  * @retval status
  */
uint8_t  USBD_CDC_RegisterInterface(USBD_HandleTypeDef   *pdev,
                                    USBD_CDC_ItfTypeDef *fops)
{
  uint8_t  ret = USBD_FAIL;

  if (fops != NULL)
  {
    pdev->pUserData = fops;
    ret = USBD_OK;
  }

  return ret;
}

/**
  * @brief  USBD_CDC_SetTxBuffer
  * @param  pdev: device instance
  * @param  cdc_idx: CDC index (0, 1, 2)
  * @param  pbuff: Tx Buffer
  * @retval status
  */
uint8_t  USBD_CDC_SetTxBuffer(USBD_HandleTypeDef   *pdev,
                              uint8_t cdc_idx,
                              uint8_t  *pbuff,
                              uint16_t length)
{
  USBD_CDC_HandleTypeDef   *hcdc = (USBD_CDC_HandleTypeDef *) pdev->pClassData;

  if (hcdc == NULL) return USBD_FAIL;
  
  switch(cdc_idx) 
  {
    case 0:
      hcdc->TxBuffer1 = pbuff;
      hcdc->TxLength1 = length;
      return USBD_OK;
    case 1:
      hcdc->TxBuffer2 = pbuff;
      hcdc->TxLength2 = length;
      return USBD_OK;
    case 2:
      hcdc->TxBuffer3 = pbuff;
      hcdc->TxLength3 = length;
      return USBD_OK;
    default:
      return USBD_FAIL;
  }
}


/**
  * @brief  USBD_CDC_SetRxBuffer
  * @param  pdev: device instance
  * @param  cdc_idx: CDC index (0, 1, 2)
  * @param  pbuff: Rx Buffer
  * @retval status
  */
uint8_t  USBD_CDC_SetRxBuffer(USBD_HandleTypeDef   *pdev,
                              uint8_t cdc_idx,
                              uint8_t  *pbuff)
{
  USBD_CDC_HandleTypeDef   *hcdc = (USBD_CDC_HandleTypeDef *) pdev->pClassData;
  
  if (hcdc == NULL) return USBD_FAIL;
  
  switch(cdc_idx) {
    case 0:
      hcdc->RxBuffer1 = pbuff;
      break;
    case 1:
      hcdc->RxBuffer2 = pbuff;
      break;
    case 2:
      hcdc->RxBuffer3 = pbuff;
      break;
    default:
      return USBD_FAIL;
  }
  
  return USBD_OK;
}

/**
  * @brief  USBD_CDC_TransmitPacket
  *         Transmit packet on IN endpoint
  * @param  pdev: device instance
  * @param  cdc_idx: CDC index (0, 1, 2)
  * @retval status
  */
uint8_t  USBD_CDC_TransmitPacket(USBD_HandleTypeDef *pdev, uint8_t cdc_idx)
{
  USBD_CDC_HandleTypeDef   *hcdc = (USBD_CDC_HandleTypeDef *) pdev->pClassData;
  
  if (pdev->pClassData == NULL)
  {
    return USBD_FAIL;
  }
  
  switch(cdc_idx) {
    case 0:
      if (hcdc->TxState1 == 0U)
      {
        hcdc->TxState1 = 1U;
        pdev->ep_in[CDC1_IN_EP & 0xFU].total_length = hcdc->TxLength1;
        USBD_LL_Transmit(pdev, CDC1_IN_EP, hcdc->TxBuffer1, (uint16_t)hcdc->TxLength1);
        return USBD_OK;
      }
      break;
    case 1:
      if (hcdc->TxState2 == 0U)
      {
        hcdc->TxState2 = 1U;
        pdev->ep_in[CDC2_IN_EP & 0xFU].total_length = hcdc->TxLength2;
        USBD_LL_Transmit(pdev, CDC2_IN_EP, hcdc->TxBuffer2, (uint16_t)hcdc->TxLength2);
        return USBD_OK;
      }
      break;
    case 2:
      if (hcdc->TxState3 == 0U)
      {
        hcdc->TxState3 = 1U;
        pdev->ep_in[CDC3_IN_EP & 0xFU].total_length = hcdc->TxLength3;
        USBD_LL_Transmit(pdev, CDC3_IN_EP, hcdc->TxBuffer3, (uint16_t)hcdc->TxLength3);
        return USBD_OK;
      }
      break;
  }
  
  return USBD_BUSY;
}


/**
  * @brief  USBD_CDC_ReceivePacket
  *         prepare OUT Endpoint for reception
  * @param  pdev: device instance
  * @param  cdc_idx: CDC index (0, 1, 2)
  * @retval status
  */
uint8_t  USBD_CDC_ReceivePacket(USBD_HandleTypeDef *pdev, uint8_t cdc_idx)
{
  USBD_CDC_HandleTypeDef   *hcdc = (USBD_CDC_HandleTypeDef *) pdev->pClassData;
  
  if (pdev->pClassData == NULL)
  {
    return USBD_FAIL;
  }
  
  if (pdev->dev_speed == USBD_SPEED_HIGH)
  {
    switch(cdc_idx) {
      case 0:
        USBD_LL_PrepareReceive(pdev, CDC1_OUT_EP, hcdc->RxBuffer1, CDC_DATA_HS_OUT_PACKET_SIZE);
        break;
      case 1:
        USBD_LL_PrepareReceive(pdev, CDC2_OUT_EP, hcdc->RxBuffer2, CDC_DATA_HS_OUT_PACKET_SIZE);
        break;
      case 2:
        USBD_LL_PrepareReceive(pdev, CDC3_OUT_EP, hcdc->RxBuffer3, CDC_DATA_HS_OUT_PACKET_SIZE);
        break;
    }
  }
  else
  {
    switch(cdc_idx) {
      case 0:
        USBD_LL_PrepareReceive(pdev, CDC1_OUT_EP, hcdc->RxBuffer1, CDC_DATA_FS_OUT_PACKET_SIZE);
        break;
      case 1:
        USBD_LL_PrepareReceive(pdev, CDC2_OUT_EP, hcdc->RxBuffer2, CDC_DATA_FS_OUT_PACKET_SIZE);
        break;
      case 2:
        USBD_LL_PrepareReceive(pdev, CDC3_OUT_EP, hcdc->RxBuffer3, CDC_DATA_FS_OUT_PACKET_SIZE);
        break;
    }
  }
  
  return USBD_OK;
}
/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
