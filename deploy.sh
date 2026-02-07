#!/bin/bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
PROJECT_DIR="$SCRIPT_DIR"
QT_DIR="$HOME/Qt/6.10.1/gcc_64"
BUILD_DIR="$PROJECT_DIR/build/release"
DEPLOY_DIR="$PROJECT_DIR/deploy/uno-uma-deluxe"
APP_NAME="uno-uma-deluxe"

echo "=== Deploy script for $APP_NAME ==="

# Verify Qt installation
if [ ! -d "$QT_DIR" ]; then
    echo "ERROR: Qt not found at $QT_DIR"
    exit 1
fi

# Step 1: Build in Release mode
echo ""
echo "[1/5] Building in Release mode..."
mkdir -p "$BUILD_DIR"
cmake -S "$PROJECT_DIR" -B "$BUILD_DIR" \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_PREFIX_PATH="$QT_DIR"
cmake --build "$BUILD_DIR" --parallel "$(nproc)"

if [ ! -f "$BUILD_DIR/$APP_NAME" ]; then
    echo "ERROR: Build failed — executable not found at $BUILD_DIR/$APP_NAME"
    exit 1
fi
echo "Build successful."

# Step 2: Create deploy directory structure
echo ""
echo "[2/5] Creating deploy directory..."
rm -rf "$DEPLOY_DIR"
mkdir -p "$DEPLOY_DIR"/{bin,lib,plugins/platforms,plugins/multimedia,plugins/xcbglintegrations,resources}

# Step 3: Copy executable
echo ""
echo "[3/5] Copying executable and libraries..."
cp "$BUILD_DIR/$APP_NAME" "$DEPLOY_DIR/bin/"

# Copy Qt libraries (direct deps + transitive deps from plugins)
QT_LIBS=(
    # Direct executable dependencies
    libQt6Core.so.6
    libQt6Gui.so.6
    libQt6Widgets.so.6
    libQt6Network.so.6
    libQt6Multimedia.so.6
    libQt6Concurrent.so.6
    libQt6DBus.so.6
    # XCB platform plugin dependency
    libQt6XcbQpa.so.6
    # FFmpeg media plugin dependencies
    libQt6OpenGL.so.6
    libQt6Quick.so.6
    libQt6Qml.so.6
    libQt6QmlMeta.so.6
    libQt6QmlModels.so.6
    libQt6QmlWorkerScript.so.6
    # ICU libraries (Qt Core dependency)
    libicui18n.so.73
    libicuuc.so.73
    libicudata.so.73
    # FFmpeg libraries
    libavformat.so.61
    libavcodec.so.61
    libavutil.so.59
    libswresample.so.5
    libswscale.so.8
    # Qt FFmpeg stub libraries (VA-API, SSL, crypto)
    libQt6FFmpegStub-ssl.so.3
    libQt6FFmpegStub-crypto.so.3
    libQt6FFmpegStub-va.so.2
    libQt6FFmpegStub-va-drm.so.2
    libQt6FFmpegStub-va-x11.so.2
)

for lib in "${QT_LIBS[@]}"; do
    src="$QT_DIR/lib/$lib"
    if [ -f "$src" ]; then
        cp -L "$src" "$DEPLOY_DIR/lib/"
    else
        echo "  WARNING: $lib not found, skipping"
    fi
done
echo "  Copied ${#QT_LIBS[@]} libraries."

# Copy Qt plugins
cp -L "$QT_DIR/plugins/platforms/libqxcb.so" "$DEPLOY_DIR/plugins/platforms/"
cp -L "$QT_DIR/plugins/multimedia/libffmpegmediaplugin.so" "$DEPLOY_DIR/plugins/multimedia/"
cp -L "$QT_DIR/plugins/xcbglintegrations/"*.so "$DEPLOY_DIR/plugins/xcbglintegrations/"
echo "  Copied Qt plugins."

# Step 4: Copy resources (excluding .pdn source files)
echo ""
echo "[4/5] Copying resources..."
rsync -a --exclude='*.pdn' "$PROJECT_DIR/resources/" "$DEPLOY_DIR/resources/"
echo "  Resources copied."

# Step 5: Generate qt.conf and run.sh
echo ""
echo "[5/5] Generating qt.conf and run.sh..."

cat > "$DEPLOY_DIR/qt.conf" << 'EOF'
[Paths]
Plugins = plugins
Libraries = lib
EOF

cat > "$DEPLOY_DIR/run.sh" << 'RUNEOF'
#!/bin/bash
SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
export LD_LIBRARY_PATH="$SCRIPT_DIR/lib:${LD_LIBRARY_PATH:-}"
export QT_PLUGIN_PATH="$SCRIPT_DIR/plugins"
exec "$SCRIPT_DIR/bin/uno-uma-deluxe" "$@"
RUNEOF
chmod +x "$DEPLOY_DIR/run.sh"

# Also put qt.conf next to the executable (Qt looks for it there)
cp "$DEPLOY_DIR/qt.conf" "$DEPLOY_DIR/bin/qt.conf"

# Copy icon
cp "$PROJECT_DIR/resources/misc/icon.png" "$DEPLOY_DIR/uno-uma-deluxe.png"

# Generate install.sh
cat > "$DEPLOY_DIR/install.sh" << 'INSTALLEOF'
#!/bin/bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
INSTALL_DIR="$HOME/.local/share/uno-uma-deluxe"
DESKTOP_DIR="$HOME/.local/share/applications"
ICON_DIR="$HOME/.local/share/icons"

echo "Installing Uno Uma Deluxe..."

# Copy app files
mkdir -p "$INSTALL_DIR"
cp -r "$SCRIPT_DIR/bin" "$SCRIPT_DIR/lib" "$SCRIPT_DIR/plugins" \
      "$SCRIPT_DIR/resources" "$SCRIPT_DIR/qt.conf" "$SCRIPT_DIR/run.sh" \
      "$SCRIPT_DIR/uno-uma-deluxe.png" "$INSTALL_DIR/"
chmod +x "$INSTALL_DIR/run.sh"

# Install icon
mkdir -p "$ICON_DIR"
cp "$SCRIPT_DIR/uno-uma-deluxe.png" "$ICON_DIR/uno-uma-deluxe.png"

# Create desktop entry
mkdir -p "$DESKTOP_DIR"
cat > "$DESKTOP_DIR/uno-uma-deluxe.desktop" << DEOF
[Desktop Entry]
Name=Uno Uma Deluxe
Comment=Uno card game
Exec=$INSTALL_DIR/run.sh
Icon=$ICON_DIR/uno-uma-deluxe.png
Terminal=false
Type=Application
Categories=Game;CardGame;
DEOF

echo "Installed to $INSTALL_DIR"
echo "Desktop entry created — app should appear in your application menu."
INSTALLEOF
chmod +x "$DEPLOY_DIR/install.sh"

# Generate uninstall.sh
cat > "$DEPLOY_DIR/uninstall.sh" << 'UNINSTALLEOF'
#!/bin/bash
set -euo pipefail

rm -rf "$HOME/.local/share/uno-uma-deluxe"
rm -f "$HOME/.local/share/applications/uno-uma-deluxe.desktop"
rm -f "$HOME/.local/share/icons/uno-uma-deluxe.png"

echo "Uno Uma Deluxe uninstalled."
UNINSTALLEOF
chmod +x "$DEPLOY_DIR/uninstall.sh"

echo ""
echo "=== Deploy complete! ==="
echo "Output: $DEPLOY_DIR/"
echo ""
echo "  Run directly:  $DEPLOY_DIR/run.sh"
echo "  Install:       $DEPLOY_DIR/install.sh"
echo "  Uninstall:     $DEPLOY_DIR/uninstall.sh"
echo ""
du -sh "$DEPLOY_DIR"
