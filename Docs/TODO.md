Bugs:
* Moving compound connections targets between nodes does not work properly.
  e.g. Three test record values. 
  1. Wire two together. 
  1. Expand and collapse the target node.
  1. Move the target connection to the third
  1. Expand the third record
  1. Observe that the connection gets removed.
* Connecting to an array which already has a size modifier will remove any modifiers above its default size.
  * When the array size modifier removed, it removes those modifiers even though the new connection might set the array to a sufficiently large size.
* Moving a target connection from a valid record target to a record target of a different type does not cause the modifier to fail.
* The "*" suffix of a target feature label is not always removed directly after saving.
* The UI does not update a row directly after a failed modifier is removed, so the row stays red.
* RecordWithOptionalsFeatureTest::changes test only works if the values are default. Deactivating a non-default optional should not set the value changed flag.
* Save with changes but no project file should offer "Save As", not "Save".
* SpinBoxes do not work properly in value editor of the TestTupleType. (Open a TestTupleType in BabelWires)
* Tuples not editable in project (see TestTupleType): Only working in map editor.
* It should not be possible to drag and connect from collapsed nodes.

Things to check:
* Check that elements get sorted by ID when saved in projectData.
* The complex types used by the ChordMap function (in BabelWires-Music) suggest that my attempt at flexible maps wasn't successful
  - The types and function are doing work I thought the framework would do.
  - Review the map system: Perhaps I should just simplify it.
* Add a unit test for an identifier being modified after data serialized with same UUID. And then:
  1. Loading into project where the new identifier is already registered. Does updated identifier get saved?
  2. Or new identifier registered after identifier loaded. Does updated identifier get saved?
  See TODO in DataBundle_inl.hpp

Plugin architecture:
* Plugin selection UI.
* Plugins should be removable
  - Although maybe just in terms of availability through the registries, rather than actually unloading the code.
* Plugin dependencies (Plugins can depend on domains and possibly on other plugins)
* Domains should also not be automatically loaded
  - Domains export symbols for use by plugins. I think this isn't a blocker but it would make them weird plugins.
* Serialized files should list domains and plugins as dependencies
  - If data depends on stuff from an unloaded plugin, is it an error or a dependency?
* Ideally, CMake should not have hard-coded knowledge of plugins

Compound Data Flow:
1. Consider replacing NewValueHolder by a unique_ptr variant inside ValueHolder. This might allow unique ownership to last a bit longer and avoid some unnecessary clones.
  - Threading probably means we can never return to this state after sharing.

New features:
* Make undo move the view to the XY and scale position of the undone command.
* New "Error Map Fallback" - fails a processor if the fallback is ever used.

Unit Tests:
* Array commands with pre-existing ArraySizeModifier
* ProjectBundle serialize/deserialize - check all data is restored.

Model
* Consider a coercion system so numeric types can always be assigned.
* Bool and float types
* RationalType granularity

Domains:
* standard numeric library
* standard text library
  - Review decision to use UTF-8 as the canonical representation

Refactor:
* getChildNonConst should take a Value& not a ValueHolder&
  - The current design means that tree algorithms call copyContentsAndGetNonConst repeatedly for the same container.
  - See applyToSubvalues.
  - getChild should probably be adjusted to match, although that's more painful.
* TypeExp could be a value:
  - Among other things, type constructors could just take a single array of values.
  - Additionally, I would expect to need a value containing a type at some point.
  - Challenge: Perhaps a TypeConstructors might want to receive an unresolvable TypeExp.
* Move some of the logic in doProcess up into Node.
* Replace assert handler with own macros.
  - Provide an assert false macro that can be used in return values of arbitrary type.
* Use std::format in logs and exceptions instead of streams - Better, esp. for internationalization
* Arrays and optional modification are special-cased in the project: Could that be handled instead by a virtual "merge" method?
  - Also, they are special cased in the removeModifierCommand. Could that be handled instead by a virtual "removeModifier" method?
  - It's slightly unfortunate to have modifierData know about commands, but overall might be worth it.
* Clean up uses of toString, operator<<, serializeToString, etc. Make clear which resolves identifiers.
  - Could have a custom stream (or formatter) which has a lock on the identifier registry. Deadlock a danger here!
  - deserializeToString methods should return a tuple which includes the position after the parsed object.
  - OR deserializeToString could take a std::string_view& and update it so it points after the parsed data.
* Command::initialize could return an enum which allows a subcommand to declare that it's not needed rather than failed. (What's the use-case?)
* Can any classes be simplified using operator <=>?
* Rational should use the new Unicode utils and not require UI specialization.
  - Should be able to parse pasted unicode rationals too.
* Processors should have a register method, to reduce boilerplate (see libRegistration for MusicLib)
* registeredIdentifiers.hpp should provide a macro that defines a static get_<identifier>_id() function directly.
* Rename "Value" to "ValueWrapper" (or something like that) to avoid confusion with underlying values.

UI:
* ComplexValueEditors should work for DataLocations other than just ProjectDataLocations.
* ValueModel could be a template, to avoid all the ising and asing in the subclasses.
* The dispatcher should call a virtual method in the value type. That method would have to call a callback registered into the value type from the UI.
* No way to access the context menu if a SumType was a component of a tuple type.
  - Something like: value editors could intercept the context menu and use the widget parent chain to populate the full context menu.
  - Try to define a general pattern for populating context menus.
* Whenever a context menu item can appear, it should appear, but greyed out.
  - Consider a tooltip which explains why.
* Provide a way so user can see input AND output values when they differ.
  - The obvious approach is to give Processors could have three columns, but that would use a lot of horizontal space.
  - Could make the columns selectable on a node-by-node basis.

Parallel project processing:
* Not implemented, but code written with this in mind.
  - Access to the project state is already funnelled through AccessModelScope and UpdateModelScope.
  - The UI does not store pointers to model data (I hope).
* Investigate when use-case with expensive processing arises.
* Processors would run in background threads. When they are finished, they would:
  - lock the project,
  - updating their output features,
  - process the changes.
  - UI would then need to sync changes.
* File loading would be similar.
* Needs new UI features, since the parts of the project can be stale when processing is underway.

Ideas:
* Require commands to be serializable, to enable structured logging.
* Don't format strings in log _files_: Use JSON so they are easy to parse.
* SelectableArrays: For arrays larger than 16 elements:
  - Each element has an input drop down which selects the output array element.
  - This would be useful for complex input formats.
  - An array access processor might be a more consistent way of achieving this
* Add support for Type aliases so we don't have to define a type subclass in C++ just to avoid having a complex type name in the UI.
  - Could this be a variant in TypeExp which carries a string and another typeExp?
* TypeSystem registration could be done entirely in terms of TypeExp.
  - In Phase 1, Types would be registered, but not immediately constructed.
  - In Phase 2, they are sorted by dependency (which is available using the typeExps)
  - In Phase 3, they are constructed in dependency order.
  - The REGISTER_TYPE macro could provide some kind of default TypeConstructor.
  - Related to: obtaining a non-trivial TypeExp which constructs a compound Type.
    - This would relax requirements on generic types, where they currently must be defined using TypeExps. 
  - I think some dependency injection systems work like this.
* Could there be a C++ type for resolved identifier?

Speculative ideas:
* Programming mechanism
  - function types with map, fold, etc.
  - Consider whether existing map types could participate.

Optimizations:
* Edit tree could offer "getModifiersAbove(path)" for use in some commands. (E.g. hasAncestorConnection)
* Cache compareSubtype result.

Improvements:
* TypeConstructor caches could build up excess entries containing stale weakPtrs. These could be cleaned up every N type construction.
* Serialization:
  - No distinction is made between object arrays that have a fixed element type and those where subclasses are permitted. In Yaml, this means that type tags get repeated for every element. It _may_ be possible to determine this using traits.
* Serialization:
  - Rather than use discriminators in files with a look-up table at the end, use the UUID directly in the fields.
    - Foo'9aa73d97-4f7b-4fb3-b57d-e5be55c4e659
  - While reducing readability, it significantly improves mergeability
* Hashing:
  - specialize hashes for string literals 
  - specialize hashes for objects with a getHash method.
