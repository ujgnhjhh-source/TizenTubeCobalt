// Copyright 2026 Reis Can (reisxd). All Rights Reserved.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#include "cobalt/browser/h5vcc_tizentube/h5vcc_tizentube_impl.h"

#if BUILDFLAG(IS_ANDROID)
#include "base/android/jni_android.h"
#include "base/android/jni_string.h"
#include "base/android/scoped_java_ref.h"
#include "starboard/android/shared/starboard_bridge.h"
#endif  // BUILDFLAG(IS_ANDROID)

#include <string>
#include <variant>

#include "cobalt/browser/global_features.h"
#include "content/public/browser/render_frame_host.h"
#include "url/gurl.h"

namespace h5vcc_tizentube {
#if BUILDFLAG(IS_ANDROID)
using base::android::AttachCurrentThread;
using starboard::StarboardBridge;
#endif

// static
void H5vccTizentubeImpl::Create(
    content::RenderFrameHost* render_frame_host,
    mojo::PendingReceiver<mojom::H5vccTizentube> receiver) {
  new H5vccTizentubeImpl(*render_frame_host, std::move(receiver));
}

H5vccTizentubeImpl::H5vccTizentubeImpl(
    content::RenderFrameHost& render_frame_host,
    mojo::PendingReceiver<mojom::H5vccTizentube> receiver)
    : content::DocumentService<mojom::H5vccTizentube>(render_frame_host,
                                                       std::move(receiver)) {}

bool H5vccTizentubeImpl::IsTrustedTizenTubeFrame() const {
  const GURL& url = render_frame_host().GetLastCommittedURL();
  return render_frame_host().IsInPrimaryMainFrame() && url.SchemeIs("https") &&
         url.EffectiveIntPort() == 443 &&
         (url.host() == "www.youtube.com" || url.host() == "youtube.com");
}

void H5vccTizentubeImpl::InstallAppFromURL(const std::string& url, InstallAppFromURLCallback callback) {
  if (!IsTrustedTizenTubeFrame()) {
    std::move(callback).Run(false);
    return;
  }
  // Implementation for installing app from URL
  #if BUILDFLAG(IS_ANDROID)
    JNIEnv* env = AttachCurrentThread();
    bool result = StarboardBridge::GetInstance()->InstallAppFromURL(env, url.c_str());
    std::move(callback).Run(result);
    return;
  #endif  // BUILDFLAG(IS_ANDROID)
}

void H5vccTizentubeImpl::GetVersion(GetVersionCallback callback) {
  if (!IsTrustedTizenTubeFrame()) {
    std::move(callback).Run(std::string());
    return;
  }
  // Implementation for getting version
  #if BUILDFLAG(IS_ANDROID)
    JNIEnv* env = AttachCurrentThread();
    std::string version = StarboardBridge::GetInstance()->GetVersion(env);
    std::move(callback).Run(version);
    return;
  #endif  // BUILDFLAG(IS_ANDROID)
}

void H5vccTizentubeImpl::GetArchitecture(GetArchitectureCallback callback) {
  if (!IsTrustedTizenTubeFrame()) {
    std::move(callback).Run(std::string());
    return;
  }
  // Implementation for getting architecture
  #if BUILDFLAG(IS_ANDROID)
    JNIEnv* env = AttachCurrentThread();
    std::string architecture = StarboardBridge::GetInstance()->GetArchitecture(env);
    std::move(callback).Run(architecture);
    return;
  #endif  // BUILDFLAG(IS_ANDROID)
}

void H5vccTizentubeImpl::GetBrandAndModel(GetBrandAndModelCallback callback) {
  if (!IsTrustedTizenTubeFrame()) {
    std::move(callback).Run(std::string());
    return;
  }
  // Implementation for getting brand and model
  #if BUILDFLAG(IS_ANDROID)
    JNIEnv* env = AttachCurrentThread();
    std::string brand_and_model = StarboardBridge::GetInstance()->GetBrandAndModel(env);
    std::move(callback).Run(brand_and_model);
    return;
  #endif  // BUILDFLAG(IS_ANDROID)
}

void H5vccTizentubeImpl::SetFrameRate(float frame_rate) {
  if (!IsTrustedTizenTubeFrame()) {
    return;
  }
  #if BUILDFLAG(IS_ANDROID)
    JNIEnv* env = AttachCurrentThread();
    StarboardBridge::GetInstance()->SetFrameRate(env, frame_rate);
  #endif  // BUILDFLAG(IS_ANDROID)
  // Implementation for setting frame rate
}

void H5vccTizentubeImpl::SetUserAgent(const std::string& user_agent) {
  if (!IsTrustedTizenTubeFrame()) {
    return;
  }
  cobalt::GlobalFeatures::GetInstance()->SetSettings(
      "user_agent_override", user_agent);
}

}  // namespace h5vcc_tizentube