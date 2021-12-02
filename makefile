include makefile.inc

NOW = $(shell date +"%Y-%m-%d(%H:%M:%S %z)")

# Extra destination directories
PKGDIR = ./output/$(MACHINE)/pkg/

define create_changelog
	@$(ECHO) "Update changelog"
	mv CHANGELOG.md CHANGELOG.md.bak
	head -n 9 CHANGELOG.md.bak > CHANGELOG.md
	$(ECHO) "" >> CHANGELOG.md
	$(ECHO) "## Release $(VERSION) - $(NOW)" >> CHANGELOG.md
	$(ECHO) "" >> CHANGELOG.md
	$(GIT) log --pretty=format:"- %s" $$($(GIT) describe --tags | grep -v "merge" | cut -d'-' -f1)..HEAD  >> CHANGELOG.md
	$(ECHO) "" >> CHANGELOG.md
	tail -n +10 CHANGELOG.md.bak >> CHANGELOG.md
	rm CHANGELOG.md.bak
endef

# targets
all:
	$(MAKE) -C src all

clean:
	$(MAKE) -C src clean

install: all
	$(INSTALL) -D -p -m 0644 odl/phonebook.odl $(DEST)/etc/amx/phonebook/phonebook.odl
	$(INSTALL) -D -p -m 0644 odl/phonebook_definition.odl $(DEST)/etc/amx/phonebook/phonebook_definition.odl
	$(INSTALL) -D -p -m 0644 odl/contact_email.odl $(DEST)/etc/amx/phonebook/contact_email.odl
	$(INSTALL) -D -p -m 0644 odl/contact_phone.odl $(DEST)/etc/amx/phonebook/contact_phone.odl
	$(INSTALL) -D -p -m 0644 odl/phonebook_mibs.odl $(DEST)/etc/amx/phonebook/phonebook_mibs.odl
	$(INSTALL) -D -p -m 0644 output/$(MACHINE)/object/my-new-component.so $(DEST)/usr/lib/amx/phonebook/phonebook.so
	$(INSTALL) -d -m 0755 $(DEST)$(BINDIR)
	ln -sfr $(DEST)$(BINDIR)/amxrt $(DEST)$(BINDIR)/phonebook

package: all
	$(INSTALL) -D -p -m 0644 odl/phonebook.odl $(PKGDIR)/etc/amx/phonebook/phonebook.odl
	$(INSTALL) -D -p -m 0644 odl/phonebook_definition.odl $(PKGDIR)/etc/amx/phonebook/phonebook_definition.odl
	$(INSTALL) -D -p -m 0644 odl/contact_email.odl $(PKGDIR)/etc/amx/phonebook/contact_email.odl
	$(INSTALL) -D -p -m 0644 odl/contact_phone.odl $(PKGDIR)/etc/amx/phonebook/contact_phone.odl
	$(INSTALL) -D -p -m 0644 odl/phonebook_mibs.odl $(PKGDIR)/etc/amx/phonebook/phonebook_mibs.odl
	$(INSTALL) -D -p -m 0644 output/$(MACHINE)/object/my-new-component.so $(PKGDIR)/usr/lib/amx/phonebook/phonebook.so
	$(INSTALL) -d -m 0755 $(PKGDIR)$(BINDIR)
	cd $(PKGDIR) && $(TAR) -czvf ../$(COMPONENT)-$(VERSION).tar.gz .
	cp $(PKGDIR)../$(COMPONENT)-$(VERSION).tar.gz .
	make -C packages

changelog:
	$(call create_changelog)

doc:
	$(eval ODLFILES += odl/phonebook.odl)
	$(eval ODLFILES += odl/phonebook_definition.odl)
	$(eval ODLFILES += odl/contact_email.odl)
	$(eval ODLFILES += odl/contact_phone.odl)
	$(eval ODLFILES += odl/phonebook_mibs.odl)

	mkdir -p output/xml
	mkdir -p output/html
	mkdir -p output/confluence
	amxo-cg -Gxml,output/xml/$(COMPONENT).xml $(or $(ODLFILES), "")
	amxo-xml-to -x html -o output-dir=output/html -o title="$(COMPONENT)" -o version=$(VERSION) -o sub-title="Datamodel reference" output/xml/*.xml
	amxo-xml-to -x confluence -o output-dir=output/confluence -o title="$(COMPONENT)" -o version=$(VERSION) -o sub-title="Datamodel reference" output/xml/*.xml

.PHONY: all clean changelog install package doc