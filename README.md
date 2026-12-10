PS5 IP Browser

PS5 IP Browser is a small homebrew payload for jailbroken PlayStation 5 consoles. It allows you to launch the PS5's built-in web browser directly at a custom URL of your choice.

For example, you can configure it to open a locally hosted website, a Python web server, or any other web page accessible from your PS5.

In addition to opening the browser, the payload creates a permanent "IP Browser" tile in the Media section of the PS5 home screen. The tile remains available even after restarting your console.

Once installed, simply select the tile to open your configured URL. You don't need a PC or an ELF loader every time you want to use it.

What You Need
A jailbroken PS5 with a working jailbreak.
An ELF loader listening on port 9021, such as elfldr, etaHEN, or kstuff + websrv.
Linux, WSL, or macOS with make, python3, and Pillow installed.
The ps5-payload-sdk, extracted to /opt/ps5-payload-sdk.

Install the SDK:

bash
wget https://github.com/ps5-payload-dev/sdk/releases/latest/download/ps5-payload-sdk.zip
sudo unzip -d /opt ps5-payload-sdk.zip


Install Pillow if you haven't already:

bash
pip install pillow

Building the Payload

You can configure the destination URL when building the payload.

Examples:

bash
# Open your server using its IP address
make IP=YOUR_SERVER_IP

# Open your server using a custom port
make IP=YOUR_SERVER_IP PORT=8080

# Specify a complete URL
make URL=http://YOUR_SERVER_IP:3000/menu.html

# Customize the name displayed on the PS5 home screen
make IP=YOUR_SERVER_IP APP_NAME="My Server"


The IP address and URL are embedded into the ELF during compilation.

If you want to change the destination later, simply rebuild the payload with the new IP address or URL.

Invalid URLs, such as javascript:, are rejected.

Build Output

The following files will be generated in the build/ directory:

File	Description
ip-browser.elf	Installs or updates the Media tile and opens the browser.
ip-browser-open-only.elf	Opens the browser without modifying the PS5 home screen.
ip-browser-uninstall.elf	Removes the IP Browser tile from the home screen.
Sending the Payload to Your PS5

If your PS5 is connected to the same network and your ELF loader is listening on port 9021, you can send the payload directly:

bash
make send PS5_HOST=YOUR_PS5_IP


This command builds and sends ip-browser.elf to your PS5.

Alternatively, you can send the ELF manually:

bash
nc -q0 YOUR_PS5_IP 9021 < build/ip-browser.elf


You can also load the ELF through the payload list in etaHEN or another compatible payload manager.

Important: You only need to run ip-browser.elf once to install the tile. After installation, you can launch your configured website directly from the PS5 Media section.

How It Works
1. Launching the Browser

The payload uses:

sceSystemServiceLaunchWebBrowser(url, NULL)

This function, provided by libSceSystemService, launches the PS5's built-in web browser at the specified URL.

It initializes sceUserService before launching the browser.

2. Creating the Home Screen Tile

The payload creates the following directory:

/user/app/IPBR00001/sce_sys/

It generates and writes:

param.json – Contains the application metadata and destination URL.
icon0.png – The tile icon displayed on the PS5 home screen.

The application is registered using:

sceAppInstUtilAppInstallTitleDir

The param.json file contains:

applicationCategoryType: 65536 – Identifies the application as a Media item.
deeplinkUri – Contains the URL that the browser should open.

This allows the PS5 to launch the browser directly from the tile without requiring a traditional application executable (eboot.bin).

3. Generating the Assets

The script tools/gen_assets.py automatically generates:

The param.json configuration file.
A 512 × 512 pixel icon displaying the configured IP address.
Troubleshooting

Nothing happens or an error appears (0x8…):

Make sure your jailbreak is active.
Check that your ELF loader is running.
Verify that the loader is listening on port 9021.

The tile does not appear:

Restart your PS5 or reopen the Media section.
Run ip-browser.elf again if necessary.

The website does not load:

Make sure your server is accessible from your PS5.
Check that both devices are connected to a network that allows communication between them.
Verify that the IP address and port are correct.
Test the URL from another device on the same network.

Need multiple tiles with different URLs?

You can specify a different title ID when building:

bash
make TITLE_ID=IPBR00002 IP=YOUR_SERVER_IP


Each title ID must consist of exactly four uppercase letters followed by five digits.

For example:

IPBR00001
IPBR00002
IPBR00003

This allows you to create multiple browser tiles, each pointing to a different website or server.

Summary: PS5 IP Browser makes it easy to access your own web servers and websites directly from the PS5 home screen. Configure your destination URL once, install the payload, and launch your website whenever you want using the dedicated Media tile.
