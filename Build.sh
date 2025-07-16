# Remove any existing Build directory.
rm -rf Build

# Make a new Build directory.
mkdir Build

# Build the Tracer.
cd ./Tracer
cmake -B build
cmake --build build
cd ..

# Copy the Tracer files to the Build directory.
cp ./Tracer/build/libmhound-tracer.so ./Build/libmhound-tracer.so
cp ./Tracer/build/mhound ./Build/mhound
cp -r ./Tracer/build/IntegrationTestPrograms ./Build/IntegrationTestPrograms
cp ./Tracer/build/UnitTestRunner ./Build/UnitTestRunner
cp ./Tracer/build/IntegrationTestRunner ./Build/IntegrationTestRunner

# Build the Analyser.
cd ./Analyser
npm install
sudo npm run make

# Copy the Analyser to the Build directory.
cd ./out/make/zip/linux
architecture="$(ls -d */ | head -n 1)" # Get the architecture (the only directory in ./out/make/deb)
cd "$architecture"
zipFile="$(find . -maxdepth 1 -type f -name "*.zip")"
unzip -o $zipFile
unzippedFile="$(find . -maxdepth 1 -type d -name "mhound*")"
mv $unzippedFile ../../../../../../Build/analyser
cd ../../../../../../

# Make everything have the right permissions.
sudo chown -R $SUDO_USER:$SUDO_USER ./Build
sudo chmod +x ./Build/mhound
