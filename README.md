PS5 IP Browser

Open the PS5's built-in web browser directly at your own IP address or custom URL.

PS5 IP Browser is a lightweight homebrew payload that allows you to launch the PlayStation 5's built-in web browser at a destination of your choice.

It can also create a dedicated IP Browser tile in the Media section of the PS5 home screen. Once installed, simply select the tile to open your configured website.

No need to manually enter an IP address every time.

Features
Custom URL support – Configure your own IP address, port, or complete URL.
Home screen integration – Creates a dedicated tile in the PS5 Media section.
Persistent tile – The tile remains available after restarting the console.
Direct browser launch – Opens the built-in PS5 web browser automatically.
Open-only payload – Launch the browser without modifying the home screen.
Uninstaller – Easily remove the installed home screen tile.
Multiple tiles – Create multiple tiles with different destinations.
Requirements
A jailbroken PlayStation 5.
A working ELF loader listening on port 9021, such as elfldr, etaHEN, or another compatible loader.
Linux, WSL, or macOS.
make, python3, and Pillow.
PS5 Payload SDK.

Important: This project requires a jailbroken PS5 to execute the payload. It is not designed to run on a stock, non-jailbroken console.

Installation
1. Install the PS5 Payload SDK

Download the latest SDK release:

https://github.com/ps5-payload-dev/sdk/releases

Extract it to:

/opt/ps5-payload-sdk

2. Install Python dependencies
bash
pip install pillow

3. Configure your destination URL

Before building, specify your own IP address or URL.

Examples:

Open a server using its IP address:

bash
make IP=YOUR_SERVER_IP


Use a custom port:

bash
make IP=YOUR_SERVER_IP PORT=8080


Specify a complete URL:

bash
make URL=http://YOUR_SERVER_IP:3000/menu.html


Customize the home screen tile name:

bash
make IP=YOUR_SERVER_IP APP_NAME="My Server"


Important: Your destination URL is embedded into the payload during compilation. You must rebuild the payload whenever you want to change the destination.

Build Output

The following ELF files are generated in the build/ directory:

File	Description
ip-browser.elf	Installs/updates the Media tile and opens the browser.
ip-browser-open-only.elf	Opens the browser without modifying the home screen.
ip-browser-uninstall.elf	Removes the IP Browser tile.
Sending the Payload

Make sure your PS5 is jailbroken and an ELF loader is running.

To build and send the payload directly:

bash
make send PS5_HOST=YOUR_PS5_IP


Alternatively, send the ELF manually:

bash
nc -q0 YOUR_PS5_IP 9021 < build/ip-browser.elf


You can also load the ELF through etaHEN or another compatible payload manager.

You only need to install the main payload once. After installation, the IP Browser tile can be used directly from the PS5 home screen.

Multiple Browser Tiles

You can create multiple tiles pointing to different destinations by changing the title ID.

Example:

bash
make TITLE_ID=IPBR00001 IP=YOUR_SERVER_IP

bash
make TITLE_ID=IPBR00002 IP=ANOTHER_SERVER_IP


Each title ID must contain exactly four uppercase letters followed by five digits.

How It Works

PS5 IP Browser uses existing PS5 system functions to launch the built-in web browser.

sceSystemServiceLaunchWebBrowser launches the browser at the configured URL.
sceUserServiceInitialize initializes the user service.
sceAppInstUtilAppInstallTitleDir registers the custom Media tile.
param.json contains the application metadata and destination URL.
icon0.png contains the generated home screen icon.

The payload generates the required application assets during compilation. A traditional application executable (eboot.bin) is not required for this tile-based approach.

Testing

This project was vibe-coded with AI assistance and subsequently tested by a human on real PS5 hardware.

Tested configuration:

Console: PlayStation 5
Firmware: 13.60
Jailbreak: Active

The project has been tested on an actual jailbroken PS5 rather than relying exclusively on emulation or static code inspection.

A jailbreak and compatible ELF loader are required to execute the payload.

Credits & Acknowledgements

Special thanks to the developers and contributors of the tools and projects that make PS5 homebrew development possible.

PS5 Payload SDK – For the PS5 payload development toolchain.
ps5-payload-dev – For their PS5 homebrew development tools and resources.
etaHEN – For the PS5 homebrew environment.
OpenAI – For AI-assisted development.
Disclaimer

This project is provided for educational and homebrew development purposes.

Use it at your own risk. The author is not responsible for any damage, data loss, or other issues resulting from its use.

PlayStation is a trademark of Sony Interactive Entertainment. This project is unofficial and is not affiliated with or endorsed by Sony.

License

See the LICENSE file for licensing information.

Made for the PS5 homebrew community.
