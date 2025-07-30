/****************************************************************************
**
** SPDX-License-Identifier: BSD-2-Clause-Patent
**
** SPDX-FileCopyrightText: Copyright (c) 2023 SoftAtHome
**
** Redistribution and use in source and binary forms, with or
** without modification, are permitted provided that the following
** conditions are met:
**
** 1. Redistributions of source code must retain the above copyright
** notice, this list of conditions and the following disclaimer.
**
** 2. Redistributions in binary form must reproduce the above
** copyright notice, this list of conditions and the following
** disclaimer in the documentation and/or other materials provided
** with the distribution.
**
** Subject to the terms and conditions of this license, each
** copyright holder and contributor hereby grants to those receiving
** rights under this license a perpetual, worldwide, non-exclusive,
** no-charge, royalty-free, irrevocable (except for failure to
** satisfy the conditions of this license) patent license to make,
** have made, use, offer to sell, sell, import, and otherwise
** transfer this software, where such license applies only to those
** patent claims, already acquired or hereafter acquired, licensable
** by such copyright holder or contributor that are necessarily
** infringed by:
**
** (a) their Contribution(s) (the licensed copyrights of copyright
** holders and non-copyrightable additions of contributors, in
** source or binary form) alone; or
**
** (b) combination of their Contribution(s) with the work of
** authorship to which such Contribution(s) was added by such
** copyright holder or contributor, if, at the time the Contribution
** is added, such addition causes such combination to be necessarily
** infringed. The patent license shall not apply to any other
** combinations which include the Contribution.
**
** Except as expressly stated above, no rights or licenses from any
** copyright holder or contributor is granted under this license,
** whether expressly, by implication, estoppel or otherwise.
**
** DISCLAIMER
**
** THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND
** CONTRIBUTORS "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES,
** INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF
** MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
** DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDERS OR
** CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
** SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
** LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF
** USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED
** AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
** LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN
** ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
** POSSIBILITY OF SUCH DAMAGE.
**
****************************************************************************/
#ifndef __TR181_DISCOVERY_H__
#define __TR181_DISCOVERY_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <sys/types.h>
#include <sys/socket.h>
#include <net/ethernet.h>
#include <ipat/ipat.h>
#include <amxp/amxp.h>
#include <amxc/amxc.h>
#include <amxd/amxd_object.h>

#define UUID_LEN 36
#define UUID_LABEL "uuid:"

#define IP_V4_LEN 16

#define UPNP_DISC_ERRCODE "error_code"
#define UPNP_DISC_EXPIRES "expires"
#define UPNP_DISC_DEVID "device_id"
#define UPNP_DISC_DEVTYPE "device_type"
#define UPNP_DISC_SERVICETYPE "service_type"
#define UPNP_DISC_SERVICEVER "service_version"
#define UPNP_DISC_LOCATION "location"
#define UPNP_DISC_OS "os"
#define UPNP_DISC_DATE "date"
#define UPNP_DISC_EXT "ext"
#define UPNP_DISC_USN "usn"

#define UPNP_SIGNAL_DISC_INFO "disc_info"
#define UPNP_SIGNAL_DISC_BYEBYE "disc_byebye"

typedef enum {
    UPNP_DISCOVERY_TYPE_ROOTDEVICE = 0,
    UPNP_DISCOVERY_TYPE_DEVICE,
    UPNP_DISCOVERY_TYPE_SERVICE,
    UPNP_DISCOVERY_TYPE_UNKNOWN
} upnp_discovery_type_e;

#define UPNP_DISCOVERY_ROOTDEVICE_OBJ_PATH "UPnPDiscovery.RootDevice."
#define UPNP_DISCOVERY_DEVICE_OBJ_PATH "UPnPDiscovery.Device."
#define UPNP_DISCOVERY_SERVICE_OBJ_PATH "UPnPDiscovery.Service."
#define UPNP_DISCOVERY_DEVICE_USP_PATH "Device.UPnP.Discovery.Device."
#define UPNP_DISCOVERY_SERVICE_USP_PATH "Device.UPnP.Discovery.Service."
#define UPNP_DISCOVERY_ROOTDEVICE_USP_PATH "Device.UPnP.Discovery.RootDevice."
#define UPNP_DESCRIPTION_DEVICE_USP_PATH "Device.UPnP.Description.DeviceInstance."

typedef struct lan_range_s {
    amxc_llist_it_t it;
    ipat_t range;
} lan_range_t;

typedef struct upnp_discovery_item_s {
    amxp_timer_t* lease;
} upnp_discovery_item_t;

int upnp_discovery_init(void);
int upnp_discovery_cleanup(void);
int upnp_discovery_start(void);
void upnp_discovery_stop(void);
upnp_discovery_item_t* upnp_discovery_item_new(void);
void upnp_discovery_item_delete(amxd_object_t* object);
void upnp_discovery_item_alive(amxd_object_t* item);
void upnp_discovery_item_byebye(amxd_object_t* item);
amxd_object_t* upnp_disc_get_item_by_key(const amxd_object_t* list, const char* value, const char* key);
void upnp_discovery_service_added(amxd_object_t* service);
void upnp_discovery_device_added(amxd_object_t* device);
void upnp_discovery_check_device_services(amxd_object_t* device);

void _upnp_discovery_service_added(const char* const sig_name, const amxc_var_t* const data, void* const priv);
void _upnp_discovery_device_added(const char* const sig_name, const amxc_var_t* const data, void* const priv);
amxd_status_t _dm_discovery_item_destroyed(amxd_object_t* object, amxd_param_t* param, amxd_action_t reason, const amxc_var_t* const args, amxc_var_t* const retval, void* priv);
#ifdef __cplusplus
}
#endif

#endif // __TR181_DISCOVERY_H__
