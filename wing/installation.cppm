// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

export module wing.installation;

import wing.registry;
import std;

export namespace wing {

std::vector<std::string> GetInstalledSoftwareRegistryKeyPaths();

RegistryKey OpenOrCreateRegistryKeyForSoftwareKey(const std::string& softwareKey);
void DeleteRegistryKeyForSoftwareKey(const std::string& softwareKey);

} // wing
