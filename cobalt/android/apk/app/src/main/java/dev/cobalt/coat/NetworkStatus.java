// Copyright 2021 The Cobalt Authors. All Rights Reserved.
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

package dev.cobalt.coat;

import static dev.cobalt.util.Log.TAG;

import android.content.Context;
import android.net.ConnectivityManager;
import android.net.ConnectivityManager.NetworkCallback;
import android.net.Network;
import android.net.NetworkCapabilities;
import android.os.Handler;
import android.os.Looper;
import dev.cobalt.util.JavaSwitches;
import dev.cobalt.util.Log;
import org.chromium.base.CommandLine;

/** Class to help Cobalt monitor status change. */
public class NetworkStatus {

  private NetworkCallback mNetworkCallback;
  private ConnectivityManager mConnectivityManager;
  private final Handler mMainHandler = new Handler(Looper.getMainLooper());
  private boolean mCallbackAdded = false;
  private boolean mLastReportedOnline;

  static class CobaltNetworkCallback extends ConnectivityManager.NetworkCallback {
    private final NetworkStatus mNetworkStatus;

    /** Constructor for CobaltNetworkCallback */
    public CobaltNetworkCallback(NetworkStatus networkStatus, Handler handler) {
      super();
      mNetworkStatus = networkStatus;
    }

    @Override
    public void onAvailable(Network network) {
      // onAvailable only means that a network exists. Android may still be validating it.
      mNetworkStatus.updateCurrentNetworkStatus();
    }

    @Override
    public void onCapabilitiesChanged(Network network, NetworkCapabilities capabilities) {
      mNetworkStatus.sendStatusChange(hasInternetAccess(capabilities));
    }

    @Override
    public void onLost(Network network) {
      // A replacement default network may already be active. Re-check it instead of
      // unconditionally reporting offline for the network that was lost.
      mNetworkStatus.updateCurrentNetworkStatus();
    }
  }

  private static boolean hasInternetAccess(NetworkCapabilities capabilities) {
    return capabilities != null
        && capabilities.hasCapability(NetworkCapabilities.NET_CAPABILITY_INTERNET)
        && capabilities.hasCapability(NetworkCapabilities.NET_CAPABILITY_VALIDATED);
  }

  private void updateCurrentNetworkStatus() {
    if (mConnectivityManager == null) {
      sendStatusChange(false);
      return;
    }

    Network activeNetwork = mConnectivityManager.getActiveNetwork();
    NetworkCapabilities capabilities =
        activeNetwork != null ? mConnectivityManager.getNetworkCapabilities(activeNetwork) : null;
    sendStatusChange(hasInternetAccess(capabilities));
  }

  public void sendStatusChange(final boolean online) {
    mMainHandler.post(
        new Runnable() {
          @Override
          public void run() {
            sendStatusChangeInternal(online);
          }
        });
  }

  private void sendStatusChangeInternal(boolean online) {
    if (mLastReportedOnline == online) {
      return;
    }
    mLastReportedOnline = online;

    // NetworkStatus receives Context and lacks a reference to CobaltActivity/getJavaSwitches(),
    // so it queries the global CommandLine singleton for the converted command-line switch.
    if (CommandLine.isInitialized()
        && CommandLine.getInstance().hasSwitch(JavaSwitches.USE_STARBOARD_LIFECYCLE_SWITCH)) {
      AppEventBridge.handleOsNetworkEvent(online);
    }
  }

  public NetworkStatus(Context appContext) {
    mConnectivityManager =
        (ConnectivityManager) appContext.getSystemService(Context.CONNECTIVITY_SERVICE);
    Log.i(TAG, "Opening NetworkStatus");
    mNetworkCallback = new CobaltNetworkCallback(this, mMainHandler);
    if (mConnectivityManager != null) {
      mConnectivityManager.registerDefaultNetworkCallback(mNetworkCallback);
      mCallbackAdded = true;
      updateCurrentNetworkStatus();
    } else {
      Log.w(TAG, "Connectivity service is unavailable");
      sendStatusChange(false);
    }
  }

  public void beforeStartOrResume() {
    if (mConnectivityManager != null && !mCallbackAdded) {
      mConnectivityManager.registerDefaultNetworkCallback(mNetworkCallback);
      mCallbackAdded = true;
      updateCurrentNetworkStatus();
    }
  }

  public void beforeSuspend() {
    if (mConnectivityManager != null && mCallbackAdded) {
      mConnectivityManager.unregisterNetworkCallback(mNetworkCallback);
      mCallbackAdded = false;
    }
  }

  public boolean isConnected() {
    if (mConnectivityManager == null) {
      return false;
    }

    Network activeNetwork = mConnectivityManager.getActiveNetwork();
    if (activeNetwork == null) {
      return false;
    }

    return hasInternetAccess(mConnectivityManager.getNetworkCapabilities(activeNetwork));
  }

  // private native void nativeOnNetworkStatusChange(boolean online);
}
